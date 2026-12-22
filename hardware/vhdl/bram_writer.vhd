----------------------------------------------------------------------------------
-- bram_writer.vhd   (Assignment 1, IMU data acquisition)
--
-- Sits between the Lab 2 SPI controller (CTRL) and BRAM port B.
-- There is NO separate GPIO any more: the request comes through BRAM word 0.
--
-- Handshake (all through the shared BRAM, word = 32 bit, byte address = 4 * word):
--   word 0 : COMMAND word. Written by the CPU, cleared by this block.
--              bit 0 = read the accelerometer
--              bit 1 = read the gyroscope
--              bit 2 = REQ  ("give me one sample")
--            CPU writes (mode | REQ) into word 0.
--            This block polls word 0 all the time. When it sees REQ with a mode it
--            reads the IMU, writes the values and finally writes 0 into word 0.
--            word 0 = 0 therefore means "sample is ready / FPGA is idle".
--   word 1 : accel X (signed 16 bit, sign-extended to 32)
--   word 2 : accel Y
--   word 3 : accel Z
--   word 4 : gyro  X
--   word 5 : gyro  Y
--   word 6 : gyro  Z
--   word 7 : sample counter (counts finished samples, written BEFORE word 0 is cleared)
--
-- Order of the writes in one sample:  words 1..6 (only the sensors that were asked for),
--                                      word 7 (counter), word 0 := 0 (done) LAST.
--
-- mode bits "01" = accel only, "10" = gyro only, "11" = both.
-- REQ with mode "00" is ignored.
--
-- Port B is used for READING word 0 too, so doutb of the Block Memory Generator must be
-- connected to bram_dout. The read latency of the memory (1 or 2 clocks) does not matter:
-- the block keeps reading word 0 every clock while it waits and only accepts a request
-- when two consecutive reads are identical (this also protects against the one bad read
-- that can happen when the CPU writes word 0 at the very same moment).
-- Everything runs on the SAME clock as CTRL (clk_div, about 2 MHz).
----------------------------------------------------------------------------------
library IEEE;
use IEEE.STD_LOGIC_1164.ALL;
use IEEE.NUMERIC_STD.ALL;

entity bram_writer is
    generic (
        ADDR_W : natural := 32          -- port B byte-address width: the Block Memory Generator addrb pin is 32 bits wide
    );
    port (
        clk        : in  std_logic;     -- clk_div, same clock as CTRL
        rst        : in  std_logic;     -- active high, like CTRL

        -- to / from CTRL
        ctrl_addr  : out std_logic_vector(7 downto 0);   -- CTRL addr1
        ctrl_data  : in  std_logic_vector(7 downto 0);   -- CTRL data1
        ctrl_ready : in  std_logic;                      -- CTRL data_ready (1 clock pulse)

        -- BRAM port B pins (go to the Block Memory Generator port B)
        bram_clk   : out std_logic;
        bram_en    : out std_logic;
        bram_we    : out std_logic_vector(3 downto 0);
        bram_addr  : out std_logic_vector(ADDR_W-1 downto 0);
        bram_din   : out std_logic_vector(31 downto 0);
        bram_dout  : in  std_logic_vector(31 downto 0);  -- doutb: used to read the command word

        -- optional status LEDs (leave unconnected if not wanted)
        led_sample : out std_logic;     -- toggles every finished sample
        led_mode   : out std_logic      -- on while a sample is being taken
    );
end bram_writer;

architecture rtl of bram_writer is

    -- IDLE        : read word 0 every clock, wait for REQ + mode
    -- READ_REGS   : fetch 6 bytes (accel block and/or gyro block) from the IMU through CTRL
    -- WRITE_WORDS : write the (up to) 6 values into BRAM words 1..6, one word per clock
    -- WR_CNT      : write the counter into word 7
    -- WR_DONE     : write 0 into word 0 = "done"
    -- SETTLE      : keep reading word 0 for a few clocks so old read data is flushed out
    type state_t is (IDLE, READ_REGS, WRITE_WORDS, WR_CNT, WR_DONE, SETTLE);
    signal state : state_t := IDLE;

    constant SETTLE_CLKS : natural := 6;        -- longer than the memory read latency

    signal cmd_prev : std_logic_vector(31 downto 0) := (others => '0');   -- word 0 as read one clock ago
    signal settle_cnt : natural range 0 to SETTLE_CLKS := 0;

    -- buf(0..5)  = accel bytes (X_L, X_H, Y_L, Y_H, Z_L, Z_H)
    -- buf(6..11) = gyro  bytes (same order)
    type byte_array_t is array (0 to 11) of std_logic_vector(7 downto 0);
    signal buf     : byte_array_t := (others => (others => '0'));
    signal idx     : unsigned(2 downto 0) := (others => '0');   -- which register inside the block (0..5)
    signal widx    : unsigned(2 downto 0) := (others => '0');   -- which value is written (0..5 -> BRAM word 1..6)
    signal seg_gyro: std_logic := '0';                          -- 0 = reading the accel block, 1 = reading the gyro block
    signal do_accel, do_gyro : std_logic := '0';                -- mode copied from word 0 at the start of a sample
    signal skip_first : std_logic := '0';                       -- 1 = the next ctrl_ready is not used (see READ_REGS)
    signal counter : unsigned(31 downto 0) := (others => '0');
    signal led_t   : std_logic := '0';

    constant GYRO_BASE  : unsigned(7 downto 0) := x"22";        -- OUTX_L_G
    constant ACCEL_BASE : unsigned(7 downto 0) := x"28";        -- OUTX_L_A
    signal base_addr : unsigned(7 downto 0);

    function word_addr(w : natural) return std_logic_vector is
    begin
        return std_logic_vector(to_unsigned(w * 4, ADDR_W));    -- byte address
    end function;

begin

    -- Register to read next = base of the current block + idx.
    base_addr <= GYRO_BASE when seg_gyro = '1' else ACCEL_BASE;
    ctrl_addr <= std_logic_vector(base_addr + resize(idx, 8));

    bram_clk   <= clk;          -- port B runs on our clock

    led_sample <= led_t;
    led_mode   <= do_accel or do_gyro;

    process(clk)
    begin
        if rising_edge(clk) then
            if rst = '1' then
                state    <= IDLE;
                idx      <= (others => '0');
                widx     <= (others => '0');
                seg_gyro <= '0';
                do_accel <= '0';
                do_gyro  <= '0';
                skip_first <= '0';
                cmd_prev <= (others => '0');
                settle_cnt <= 0;
                counter  <= (others => '0');
                bram_en  <= '0';
                bram_we  <= (others => '0');
                bram_addr <= (others => '0');
                bram_din <= (others => '0');
                led_t    <= '0';
            else
                -- defaults: no BRAM access this clock
                bram_en <= '0';
                bram_we <= (others => '0');

                case state is

                    when IDLE =>
                        idx      <= (others => '0');
                        widx     <= (others => '0');
                        seg_gyro <= '0';
                        -- read word 0 again and again (we = 0 means read)
                        bram_en   <= '1';
                        bram_addr <= word_addr(0);
                        cmd_prev  <= bram_dout;
                        -- REQ (bit 2) with at least one sensor (bits 1..0), seen on two reads in a row
                        if bram_dout(2) = '1' and bram_dout(1 downto 0) /= "00" and bram_dout = cmd_prev then
                            do_accel   <= bram_dout(0);         -- remember the mode for this whole sample
                            do_gyro    <= bram_dout(1);
                            seg_gyro   <= bram_dout(1) and not bram_dout(0);   -- gyro block first only in gyro-only mode
                            skip_first <= '1';
                            state      <= READ_REGS;
                        end if;

                    when READ_REGS =>
                        -- The SPI transaction that is already running when the request arrives may have
                        -- latched an older register address. So the first ctrl_ready is thrown away;
                        -- every later transaction starts after ctrl_addr is stable and is therefore correct.
                        if ctrl_ready = '1' and skip_first = '1' then
                            skip_first <= '0';
                        elsif ctrl_ready = '1' then
                            if seg_gyro = '1' then
                                buf(6 + to_integer(idx)) <= ctrl_data;
                            else
                                buf(to_integer(idx))     <= ctrl_data;
                            end if;

                            if idx = 5 then
                                idx <= (others => '0');         -- CTRL goes back to the first register of a block
                                if seg_gyro = '0' and do_gyro = '1' then
                                    seg_gyro <= '1';            -- accel block done, now read the gyro block (0x22..)
                                else
                                    widx  <= (others => '0');
                                    state <= WRITE_WORDS;       -- everything we need has been read
                                end if;
                            else
                                idx <= idx + 1;
                            end if;
                        end if;

                    when WRITE_WORDS =>
                        -- widx 0..2 = accel X, Y, Z -> BRAM words 1..3
                        -- widx 3..5 = gyro  X, Y, Z -> BRAM words 4..6
                        -- a value is only written if its sensor is enabled in this sample
                        if (widx < 3 and do_accel = '1') or (widx >= 3 and do_gyro = '1') then
                            bram_en   <= '1';
                            bram_we   <= "1111";
                            bram_addr <= word_addr(1 + to_integer(widx));
                            bram_din  <= std_logic_vector(resize(signed(std_logic_vector'(
                                             buf(2 * to_integer(widx) + 1) & buf(2 * to_integer(widx)))), 32));
                        end if;
                        if widx = 5 then
                            state <= WR_CNT;
                        else
                            widx <= widx + 1;
                        end if;

                    when WR_CNT =>                      -- counter into word 7, still BEFORE the done signal
                        bram_en   <= '1';
                        bram_we   <= "1111";
                        bram_addr <= word_addr(7);
                        bram_din  <= std_logic_vector(counter + 1);
                        counter   <= counter + 1;
                        led_t     <= not led_t;
                        state     <= WR_DONE;

                    when WR_DONE =>                     -- word 0 := 0  =  "sample is ready", LAST write
                        bram_en   <= '1';
                        bram_we   <= "1111";
                        bram_addr <= word_addr(0);
                        bram_din  <= (others => '0');
                        cmd_prev  <= (others => '0');
                        settle_cnt <= 0;
                        state     <= SETTLE;

                    when SETTLE =>
                        -- Reads that were started before the clear are still on their way through the memory.
                        -- Keep reading word 0 and ignore the result, so the old REQ is not seen again.
                        bram_en   <= '1';
                        bram_addr <= word_addr(0);
                        cmd_prev  <= (others => '0');
                        if settle_cnt = SETTLE_CLKS - 1 then
                            state <= IDLE;
                        else
                            settle_cnt <= settle_cnt + 1;
                        end if;

                end case;
            end if;
        end if;
    end process;

end rtl;
