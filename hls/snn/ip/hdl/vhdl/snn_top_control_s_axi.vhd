-- ==============================================================
-- Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2026.1 (64-bit)
-- Tool Version Limit: 2026.06
-- Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
-- Copyright 2022-2026 Advanced Micro Devices, Inc. All Rights Reserved.
-- 
-- ==============================================================
library IEEE;
use IEEE.STD_LOGIC_1164.all;
use IEEE.NUMERIC_STD.all;

entity snn_top_control_s_axi is
generic (
    C_S_AXI_ADDR_WIDTH    : INTEGER := 16;
    C_S_AXI_DATA_WIDTH    : INTEGER := 32);
port (
    ACLK                  :in   STD_LOGIC;
    ARESET                :in   STD_LOGIC;
    ACLK_EN               :in   STD_LOGIC;
    AWADDR                :in   STD_LOGIC_VECTOR(C_S_AXI_ADDR_WIDTH-1 downto 0);
    AWVALID               :in   STD_LOGIC;
    AWREADY               :out  STD_LOGIC;
    WDATA                 :in   STD_LOGIC_VECTOR(C_S_AXI_DATA_WIDTH-1 downto 0);
    WSTRB                 :in   STD_LOGIC_VECTOR(C_S_AXI_DATA_WIDTH/8-1 downto 0);
    WVALID                :in   STD_LOGIC;
    WREADY                :out  STD_LOGIC;
    BRESP                 :out  STD_LOGIC_VECTOR(1 downto 0);
    BVALID                :out  STD_LOGIC;
    BREADY                :in   STD_LOGIC;
    ARADDR                :in   STD_LOGIC_VECTOR(C_S_AXI_ADDR_WIDTH-1 downto 0);
    ARVALID               :in   STD_LOGIC;
    ARREADY               :out  STD_LOGIC;
    RDATA                 :out  STD_LOGIC_VECTOR(C_S_AXI_DATA_WIDTH-1 downto 0);
    RRESP                 :out  STD_LOGIC_VECTOR(1 downto 0);
    RVALID                :out  STD_LOGIC;
    RREADY                :in   STD_LOGIC;
    interrupt             :out  STD_LOGIC;
    shift1                :out  STD_LOGIC_VECTOR(31 downto 0);
    th1                   :out  STD_LOGIC_VECTOR(31 downto 0);
    shift2                :out  STD_LOGIC_VECTOR(31 downto 0);
    th2                   :out  STD_LOGIC_VECTOR(31 downto 0);
    shift3                :out  STD_LOGIC_VECTOR(31 downto 0);
    th3                   :out  STD_LOGIC_VECTOR(31 downto 0);
    bfc_address0          :in   STD_LOGIC_VECTOR(2 downto 0);
    bfc_ce0               :in   STD_LOGIC;
    bfc_q0                :out  STD_LOGIC_VECTOR(31 downto 0);
    scores_address0       :in   STD_LOGIC_VECTOR(2 downto 0);
    scores_ce0            :in   STD_LOGIC;
    scores_we0            :in   STD_LOGIC;
    scores_d0             :in   STD_LOGIC_VECTOR(31 downto 0);
    b1_address0           :in   STD_LOGIC_VECTOR(4 downto 0);
    b1_ce0                :in   STD_LOGIC;
    b1_q0                 :out  STD_LOGIC_VECTOR(31 downto 0);
    b2_address0           :in   STD_LOGIC_VECTOR(4 downto 0);
    b2_ce0                :in   STD_LOGIC;
    b2_q0                 :out  STD_LOGIC_VECTOR(31 downto 0);
    b3_address0           :in   STD_LOGIC_VECTOR(4 downto 0);
    b3_ce0                :in   STD_LOGIC;
    b3_q0                 :out  STD_LOGIC_VECTOR(31 downto 0);
    pred_r                :in   STD_LOGIC_VECTOR(31 downto 0);
    pred_r_ap_vld         :in   STD_LOGIC;
    spikes_address0       :in   STD_LOGIC_VECTOR(1 downto 0);
    spikes_ce0            :in   STD_LOGIC;
    spikes_we0            :in   STD_LOGIC;
    spikes_d0             :in   STD_LOGIC_VECTOR(31 downto 0);
    wfc_address0          :in   STD_LOGIC_VECTOR(9 downto 0);
    wfc_ce0               :in   STD_LOGIC;
    wfc_q0                :out  STD_LOGIC_VECTOR(15 downto 0);
    x_address0            :in   STD_LOGIC_VECTOR(11 downto 0);
    x_ce0                 :in   STD_LOGIC;
    x_q0                  :out  STD_LOGIC_VECTOR(7 downto 0);
    w1_address0           :in   STD_LOGIC_VECTOR(10 downto 0);
    w1_ce0                :in   STD_LOGIC;
    w1_q0                 :out  STD_LOGIC_VECTOR(15 downto 0);
    w2_address0           :in   STD_LOGIC_VECTOR(12 downto 0);
    w2_ce0                :in   STD_LOGIC;
    w2_q0                 :out  STD_LOGIC_VECTOR(15 downto 0);
    w3_address0           :in   STD_LOGIC_VECTOR(12 downto 0);
    w3_ce0                :in   STD_LOGIC;
    w3_q0                 :out  STD_LOGIC_VECTOR(15 downto 0);
    ap_start              :out  STD_LOGIC;
    ap_done               :in   STD_LOGIC;
    ap_ready              :in   STD_LOGIC;
    ap_idle               :in   STD_LOGIC
);
end entity snn_top_control_s_axi;

-- ------------------------Address Info-------------------
-- Protocol Used: ap_ctrl_hs
--
-- 0x0000 : Control signals
--          bit 0  - ap_start (Read/Write/COH)
--          bit 1  - ap_done (Read/COR)
--          bit 2  - ap_idle (Read)
--          bit 3  - ap_ready (Read/COR)
--          bit 7  - auto_restart (Read/Write)
--          bit 9  - interrupt (Read)
--          others - reserved
-- 0x0004 : Global Interrupt Enable Register
--          bit 0  - Global Interrupt Enable (Read/Write)
--          others - reserved
-- 0x0008 : IP Interrupt Enable Register (Read/Write)
--          bit 0 - enable ap_done interrupt (Read/Write)
--          bit 1 - enable ap_ready interrupt (Read/Write)
--          others - reserved
-- 0x000c : IP Interrupt Status Register (Read/TOW)
--          bit 0 - ap_done (Read/TOW)
--          bit 1 - ap_ready (Read/TOW)
--          others - reserved
-- 0x0010 : Data signal of shift1
--          bit 31~0 - shift1[31:0] (Read/Write)
-- 0x0014 : reserved
-- 0x0018 : Data signal of th1
--          bit 31~0 - th1[31:0] (Read/Write)
-- 0x001c : reserved
-- 0x0020 : Data signal of shift2
--          bit 31~0 - shift2[31:0] (Read/Write)
-- 0x0024 : reserved
-- 0x0028 : Data signal of th2
--          bit 31~0 - th2[31:0] (Read/Write)
-- 0x002c : reserved
-- 0x0030 : Data signal of shift3
--          bit 31~0 - shift3[31:0] (Read/Write)
-- 0x0034 : reserved
-- 0x0038 : Data signal of th3
--          bit 31~0 - th3[31:0] (Read/Write)
-- 0x003c : reserved
-- 0x0200 : Data signal of pred_r
--          bit 31~0 - pred_r[31:0] (Read)
-- 0x0204 : Control signal of pred_r
--          bit 0  - pred_r_ap_vld (Read/COR)
--          others - reserved
-- 0x0040 ~
-- 0x005f : Memory 'bfc' (5 * 32b)
--          Word n : bit [31:0] - bfc[n]
-- 0x0060 ~
-- 0x007f : Memory 'scores' (5 * 32b)
--          Word n : bit [31:0] - scores[n]
-- 0x0080 ~
-- 0x00ff : Memory 'b1' (24 * 32b)
--          Word n : bit [31:0] - b1[n]
-- 0x0100 ~
-- 0x017f : Memory 'b2' (32 * 32b)
--          Word n : bit [31:0] - b2[n]
-- 0x0180 ~
-- 0x01ff : Memory 'b3' (32 * 32b)
--          Word n : bit [31:0] - b3[n]
-- 0x0210 ~
-- 0x021f : Memory 'spikes' (4 * 32b)
--          Word n : bit [31:0] - spikes[n]
-- 0x0800 ~
-- 0x0fff : Memory 'wfc' (960 * 16b)
--          Word n : bit [15: 0] - wfc[2n]
--                   bit [31:16] - wfc[2n+1]
-- 0x1000 ~
-- 0x1fff : Memory 'x' (2496 * 8b)
--          Word n : bit [ 7: 0] - x[4n]
--                   bit [15: 8] - x[4n+1]
--                   bit [23:16] - x[4n+2]
--                   bit [31:24] - x[4n+3]
-- 0x2000 ~
-- 0x2fff : Memory 'w1' (2016 * 16b)
--          Word n : bit [15: 0] - w1[2n]
--                   bit [31:16] - w1[2n+1]
-- 0x4000 ~
-- 0x7fff : Memory 'w2' (5376 * 16b)
--          Word n : bit [15: 0] - w2[2n]
--                   bit [31:16] - w2[2n+1]
-- 0x8000 ~
-- 0xbfff : Memory 'w3' (7168 * 16b)
--          Word n : bit [15: 0] - w3[2n]
--                   bit [31:16] - w3[2n+1]
-- (SC = Self Clear, COR = Clear on Read, TOW = Toggle on Write, COH = Clear on Handshake)

architecture behave of snn_top_control_s_axi is
attribute DowngradeIPIdentifiedWarnings : STRING;
attribute DowngradeIPIdentifiedWarnings of behave : architecture is "yes";
    type states is (wridle, wrdata, wrresp, wrreset, rdidle, rddata, rdreset);  -- read and write fsm states
    signal wstate  : states := wrreset;
    signal rstate  : states := rdreset;
    signal wnext, rnext: states;
    constant ADDR_AP_CTRL       : INTEGER := 16#0000#;
    constant ADDR_GIE           : INTEGER := 16#0004#;
    constant ADDR_IER           : INTEGER := 16#0008#;
    constant ADDR_ISR           : INTEGER := 16#000c#;
    constant ADDR_SHIFT1_DATA_0 : INTEGER := 16#0010#;
    constant ADDR_SHIFT1_CTRL   : INTEGER := 16#0014#;
    constant ADDR_TH1_DATA_0    : INTEGER := 16#0018#;
    constant ADDR_TH1_CTRL      : INTEGER := 16#001c#;
    constant ADDR_SHIFT2_DATA_0 : INTEGER := 16#0020#;
    constant ADDR_SHIFT2_CTRL   : INTEGER := 16#0024#;
    constant ADDR_TH2_DATA_0    : INTEGER := 16#0028#;
    constant ADDR_TH2_CTRL      : INTEGER := 16#002c#;
    constant ADDR_SHIFT3_DATA_0 : INTEGER := 16#0030#;
    constant ADDR_SHIFT3_CTRL   : INTEGER := 16#0034#;
    constant ADDR_TH3_DATA_0    : INTEGER := 16#0038#;
    constant ADDR_TH3_CTRL      : INTEGER := 16#003c#;
    constant ADDR_PRED_R_DATA_0 : INTEGER := 16#0200#;
    constant ADDR_PRED_R_CTRL   : INTEGER := 16#0204#;
    constant ADDR_BFC_BASE      : INTEGER := 16#0040#;
    constant ADDR_BFC_HIGH      : INTEGER := 16#005f#;
    constant ADDR_SCORES_BASE   : INTEGER := 16#0060#;
    constant ADDR_SCORES_HIGH   : INTEGER := 16#007f#;
    constant ADDR_B1_BASE       : INTEGER := 16#0080#;
    constant ADDR_B1_HIGH       : INTEGER := 16#00ff#;
    constant ADDR_B2_BASE       : INTEGER := 16#0100#;
    constant ADDR_B2_HIGH       : INTEGER := 16#017f#;
    constant ADDR_B3_BASE       : INTEGER := 16#0180#;
    constant ADDR_B3_HIGH       : INTEGER := 16#01ff#;
    constant ADDR_SPIKES_BASE   : INTEGER := 16#0210#;
    constant ADDR_SPIKES_HIGH   : INTEGER := 16#021f#;
    constant ADDR_WFC_BASE      : INTEGER := 16#0800#;
    constant ADDR_WFC_HIGH      : INTEGER := 16#0fff#;
    constant ADDR_X_BASE        : INTEGER := 16#1000#;
    constant ADDR_X_HIGH        : INTEGER := 16#1fff#;
    constant ADDR_W1_BASE       : INTEGER := 16#2000#;
    constant ADDR_W1_HIGH       : INTEGER := 16#2fff#;
    constant ADDR_W2_BASE       : INTEGER := 16#4000#;
    constant ADDR_W2_HIGH       : INTEGER := 16#7fff#;
    constant ADDR_W3_BASE       : INTEGER := 16#8000#;
    constant ADDR_W3_HIGH       : INTEGER := 16#bfff#;
    constant ADDR_BITS         : INTEGER := 16;

    signal AWREADY_t           : STD_LOGIC;
    signal WREADY_t            : STD_LOGIC;
    signal ARREADY_t           : STD_LOGIC;
    signal RVALID_t            : STD_LOGIC;
    signal BVALID_t            : STD_LOGIC;
    signal waddr               : UNSIGNED(ADDR_BITS-1 downto 0);
    signal wmask               : UNSIGNED(C_S_AXI_DATA_WIDTH-1 downto 0);
    signal aw_hs               : STD_LOGIC;
    signal w_hs                : STD_LOGIC;
    signal rdata_data          : UNSIGNED(C_S_AXI_DATA_WIDTH-1 downto 0);
    signal ar_hs               : STD_LOGIC;
    signal raddr               : UNSIGNED(ADDR_BITS-1 downto 0);
    -- internal registers
    signal int_ap_idle         : STD_LOGIC := '0';
    signal int_ap_ready        : STD_LOGIC := '0';
    signal task_ap_ready       : STD_LOGIC;
    signal int_ap_done         : STD_LOGIC := '0';
    signal task_ap_done        : STD_LOGIC;
    signal int_task_ap_done    : STD_LOGIC := '0';
    signal int_ap_start        : STD_LOGIC := '0';
    signal int_interrupt       : STD_LOGIC := '0';
    signal int_auto_restart    : STD_LOGIC := '0';
    signal auto_restart_status : STD_LOGIC := '0';
    signal auto_restart_done   : STD_LOGIC;
    signal int_gie             : STD_LOGIC := '0';
    signal int_ier             : UNSIGNED(1 downto 0) := (others => '0');
    signal int_isr             : UNSIGNED(1 downto 0) := (others => '0');
    signal int_shift1          : UNSIGNED(31 downto 0) := (others => '0');
    signal int_th1             : UNSIGNED(31 downto 0) := (others => '0');
    signal int_shift2          : UNSIGNED(31 downto 0) := (others => '0');
    signal int_th2             : UNSIGNED(31 downto 0) := (others => '0');
    signal int_shift3          : UNSIGNED(31 downto 0) := (others => '0');
    signal int_th3             : UNSIGNED(31 downto 0) := (others => '0');
    signal int_pred_r_ap_vld   : STD_LOGIC;
    signal int_pred_r          : UNSIGNED(31 downto 0) := (others => '0');
    -- memory signals
    signal int_bfc_address0    : UNSIGNED(2 downto 0);
    signal int_bfc_ce0         : STD_LOGIC;
    signal int_bfc_q0          : UNSIGNED(31 downto 0);
    signal int_bfc_address1    : UNSIGNED(2 downto 0);
    signal int_bfc_ce1         : STD_LOGIC;
    signal int_bfc_be1         : UNSIGNED(3 downto 0);
    signal int_bfc_we1         : STD_LOGIC;
    signal int_bfc_d1          : UNSIGNED(31 downto 0);
    signal int_bfc_q1          : UNSIGNED(31 downto 0);
    signal int_bfc_read        : STD_LOGIC;
    signal int_bfc_write       : STD_LOGIC;
    signal int_scores_address0 : UNSIGNED(2 downto 0);
    signal int_scores_ce0      : STD_LOGIC;
    signal int_scores_be0      : UNSIGNED(3 downto 0);
    signal int_scores_d0       : UNSIGNED(31 downto 0);
    signal int_scores_address1 : UNSIGNED(2 downto 0);
    signal int_scores_ce1      : STD_LOGIC;
    signal int_scores_q1       : UNSIGNED(31 downto 0);
    signal int_scores_read     : STD_LOGIC;
    signal int_scores_write    : STD_LOGIC;
    signal int_b1_address0     : UNSIGNED(4 downto 0);
    signal int_b1_ce0          : STD_LOGIC;
    signal int_b1_q0           : UNSIGNED(31 downto 0);
    signal int_b1_address1     : UNSIGNED(4 downto 0);
    signal int_b1_ce1          : STD_LOGIC;
    signal int_b1_be1          : UNSIGNED(3 downto 0);
    signal int_b1_we1          : STD_LOGIC;
    signal int_b1_d1           : UNSIGNED(31 downto 0);
    signal int_b1_q1           : UNSIGNED(31 downto 0);
    signal int_b1_read         : STD_LOGIC;
    signal int_b1_write        : STD_LOGIC;
    signal int_b2_address0     : UNSIGNED(4 downto 0);
    signal int_b2_ce0          : STD_LOGIC;
    signal int_b2_q0           : UNSIGNED(31 downto 0);
    signal int_b2_address1     : UNSIGNED(4 downto 0);
    signal int_b2_ce1          : STD_LOGIC;
    signal int_b2_be1          : UNSIGNED(3 downto 0);
    signal int_b2_we1          : STD_LOGIC;
    signal int_b2_d1           : UNSIGNED(31 downto 0);
    signal int_b2_q1           : UNSIGNED(31 downto 0);
    signal int_b2_read         : STD_LOGIC;
    signal int_b2_write        : STD_LOGIC;
    signal int_b3_address0     : UNSIGNED(4 downto 0);
    signal int_b3_ce0          : STD_LOGIC;
    signal int_b3_q0           : UNSIGNED(31 downto 0);
    signal int_b3_address1     : UNSIGNED(4 downto 0);
    signal int_b3_ce1          : STD_LOGIC;
    signal int_b3_be1          : UNSIGNED(3 downto 0);
    signal int_b3_we1          : STD_LOGIC;
    signal int_b3_d1           : UNSIGNED(31 downto 0);
    signal int_b3_q1           : UNSIGNED(31 downto 0);
    signal int_b3_read         : STD_LOGIC;
    signal int_b3_write        : STD_LOGIC;
    signal int_spikes_address0 : UNSIGNED(1 downto 0);
    signal int_spikes_ce0      : STD_LOGIC;
    signal int_spikes_be0      : UNSIGNED(3 downto 0);
    signal int_spikes_d0       : UNSIGNED(31 downto 0);
    signal int_spikes_address1 : UNSIGNED(1 downto 0);
    signal int_spikes_ce1      : STD_LOGIC;
    signal int_spikes_q1       : UNSIGNED(31 downto 0);
    signal int_spikes_read     : STD_LOGIC;
    signal int_spikes_write    : STD_LOGIC;
    signal int_wfc_address0    : UNSIGNED(8 downto 0);
    signal int_wfc_ce0         : STD_LOGIC;
    signal int_wfc_q0          : UNSIGNED(31 downto 0);
    signal int_wfc_address1    : UNSIGNED(8 downto 0);
    signal int_wfc_ce1         : STD_LOGIC;
    signal int_wfc_be1         : UNSIGNED(3 downto 0);
    signal int_wfc_we1         : STD_LOGIC;
    signal int_wfc_d1          : UNSIGNED(31 downto 0);
    signal int_wfc_q1          : UNSIGNED(31 downto 0);
    signal int_wfc_read        : STD_LOGIC;
    signal int_wfc_write       : STD_LOGIC;
    signal wfc_shift0          : UNSIGNED(0 downto 0);
    signal int_wfc_shift0      : UNSIGNED(0 downto 0);
    signal int_x_address0      : UNSIGNED(9 downto 0);
    signal int_x_ce0           : STD_LOGIC;
    signal int_x_q0            : UNSIGNED(31 downto 0);
    signal int_x_address1      : UNSIGNED(9 downto 0);
    signal int_x_ce1           : STD_LOGIC;
    signal int_x_be1           : UNSIGNED(3 downto 0);
    signal int_x_we1           : STD_LOGIC;
    signal int_x_d1            : UNSIGNED(31 downto 0);
    signal int_x_q1            : UNSIGNED(31 downto 0);
    signal int_x_read          : STD_LOGIC;
    signal int_x_write         : STD_LOGIC;
    signal x_shift0            : UNSIGNED(1 downto 0);
    signal int_x_shift0        : UNSIGNED(1 downto 0);
    signal int_w1_address0     : UNSIGNED(9 downto 0);
    signal int_w1_ce0          : STD_LOGIC;
    signal int_w1_q0           : UNSIGNED(31 downto 0);
    signal int_w1_address1     : UNSIGNED(9 downto 0);
    signal int_w1_ce1          : STD_LOGIC;
    signal int_w1_be1          : UNSIGNED(3 downto 0);
    signal int_w1_we1          : STD_LOGIC;
    signal int_w1_d1           : UNSIGNED(31 downto 0);
    signal int_w1_q1           : UNSIGNED(31 downto 0);
    signal int_w1_read         : STD_LOGIC;
    signal int_w1_write        : STD_LOGIC;
    signal w1_shift0           : UNSIGNED(0 downto 0);
    signal int_w1_shift0       : UNSIGNED(0 downto 0);
    signal int_w2_address0     : UNSIGNED(11 downto 0);
    signal int_w2_ce0          : STD_LOGIC;
    signal int_w2_q0           : UNSIGNED(31 downto 0);
    signal int_w2_address1     : UNSIGNED(11 downto 0);
    signal int_w2_ce1          : STD_LOGIC;
    signal int_w2_be1          : UNSIGNED(3 downto 0);
    signal int_w2_we1          : STD_LOGIC;
    signal int_w2_d1           : UNSIGNED(31 downto 0);
    signal int_w2_q1           : UNSIGNED(31 downto 0);
    signal int_w2_read         : STD_LOGIC;
    signal int_w2_write        : STD_LOGIC;
    signal w2_shift0           : UNSIGNED(0 downto 0);
    signal int_w2_shift0       : UNSIGNED(0 downto 0);
    signal int_w3_address0     : UNSIGNED(11 downto 0);
    signal int_w3_ce0          : STD_LOGIC;
    signal int_w3_q0           : UNSIGNED(31 downto 0);
    signal int_w3_address1     : UNSIGNED(11 downto 0);
    signal int_w3_ce1          : STD_LOGIC;
    signal int_w3_be1          : UNSIGNED(3 downto 0);
    signal int_w3_we1          : STD_LOGIC;
    signal int_w3_d1           : UNSIGNED(31 downto 0);
    signal int_w3_q1           : UNSIGNED(31 downto 0);
    signal int_w3_read         : STD_LOGIC;
    signal int_w3_write        : STD_LOGIC;
    signal w3_shift0           : UNSIGNED(0 downto 0);
    signal int_w3_shift0       : UNSIGNED(0 downto 0);

    component snn_top_control_s_axi_ram is
        generic (
            MEM_STYLE : STRING :="auto";
            MEM_TYPE  : STRING :="S2P";
            BYTE_WIDTH : INTEGER :=8;
            WIDTH   : INTEGER :=32;
            BYTES   : INTEGER :=4;
            DEPTH   : INTEGER :=256;
            AWIDTH  : INTEGER :=8);
        port (
            clk0    : in  STD_LOGIC;
            address0: in  UNSIGNED(AWIDTH-1 downto 0);
            ce0     : in  STD_LOGIC;
            we0     : in  UNSIGNED(BYTES-1 downto 0);
            d0      : in  UNSIGNED(WIDTH-1 downto 0);
            q0      : out UNSIGNED(WIDTH-1 downto 0);
            clk1    : in  STD_LOGIC;
            address1: in  UNSIGNED(AWIDTH-1 downto 0);
            ce1     : in  STD_LOGIC;
            we1     : in  UNSIGNED(BYTES-1 downto 0);
            d1      : in  UNSIGNED(WIDTH-1 downto 0);
            q1      : out UNSIGNED(WIDTH-1 downto 0));
    end component snn_top_control_s_axi_ram;

    function log2 (x : INTEGER) return INTEGER is
        variable n, m : INTEGER;
    begin
        n := 1;
        m := 2;
        while m < x loop
            n := n + 1;
            m := m * 2;
        end loop;
        return n;
    end function log2;

begin
-- ----------------------- Instantiation------------------
-- int_bfc
int_bfc : snn_top_control_s_axi_ram
generic map (
     MEM_STYLE  => "auto",
     MEM_TYPE   => "2P",
     BYTE_WIDTH => 8,
     WIDTH      => 32,
     BYTES      => 4,
     DEPTH      => 5,
     AWIDTH     => log2(5))
port map (
     clk0       => ACLK,
     address0   => int_bfc_address0,
     ce0        => int_bfc_ce0,
     we0        => (others=>'0'),
     d0         => (others=>'0'),
     q0         => int_bfc_q0,
     clk1       => ACLK,
     address1   => int_bfc_address1,
     ce1        => int_bfc_ce1,
     we1        => int_bfc_be1,
     d1         => int_bfc_d1,
     q1         => int_bfc_q1);
-- int_scores
int_scores : snn_top_control_s_axi_ram
generic map (
     MEM_STYLE  => "auto",
     MEM_TYPE   => "S2P",
     BYTE_WIDTH => 8,
     WIDTH      => 32,
     BYTES      => 4,
     DEPTH      => 5,
     AWIDTH     => log2(5))
port map (
     clk0       => ACLK,
     address0   => int_scores_address0,
     ce0        => int_scores_ce0,
     we0        => int_scores_be0,
     d0         => int_scores_d0,
     q0         => open,
     clk1       => ACLK,
     address1   => int_scores_address1,
     ce1        => int_scores_ce1,
     we1        => (others=>'0'),
     d1         => (others=>'0'),
     q1         => int_scores_q1);
-- int_b1
int_b1 : snn_top_control_s_axi_ram
generic map (
     MEM_STYLE  => "auto",
     MEM_TYPE   => "2P",
     BYTE_WIDTH => 8,
     WIDTH      => 32,
     BYTES      => 4,
     DEPTH      => 24,
     AWIDTH     => log2(24))
port map (
     clk0       => ACLK,
     address0   => int_b1_address0,
     ce0        => int_b1_ce0,
     we0        => (others=>'0'),
     d0         => (others=>'0'),
     q0         => int_b1_q0,
     clk1       => ACLK,
     address1   => int_b1_address1,
     ce1        => int_b1_ce1,
     we1        => int_b1_be1,
     d1         => int_b1_d1,
     q1         => int_b1_q1);
-- int_b2
int_b2 : snn_top_control_s_axi_ram
generic map (
     MEM_STYLE  => "auto",
     MEM_TYPE   => "2P",
     BYTE_WIDTH => 8,
     WIDTH      => 32,
     BYTES      => 4,
     DEPTH      => 32,
     AWIDTH     => log2(32))
port map (
     clk0       => ACLK,
     address0   => int_b2_address0,
     ce0        => int_b2_ce0,
     we0        => (others=>'0'),
     d0         => (others=>'0'),
     q0         => int_b2_q0,
     clk1       => ACLK,
     address1   => int_b2_address1,
     ce1        => int_b2_ce1,
     we1        => int_b2_be1,
     d1         => int_b2_d1,
     q1         => int_b2_q1);
-- int_b3
int_b3 : snn_top_control_s_axi_ram
generic map (
     MEM_STYLE  => "auto",
     MEM_TYPE   => "2P",
     BYTE_WIDTH => 8,
     WIDTH      => 32,
     BYTES      => 4,
     DEPTH      => 32,
     AWIDTH     => log2(32))
port map (
     clk0       => ACLK,
     address0   => int_b3_address0,
     ce0        => int_b3_ce0,
     we0        => (others=>'0'),
     d0         => (others=>'0'),
     q0         => int_b3_q0,
     clk1       => ACLK,
     address1   => int_b3_address1,
     ce1        => int_b3_ce1,
     we1        => int_b3_be1,
     d1         => int_b3_d1,
     q1         => int_b3_q1);
-- int_spikes
int_spikes : snn_top_control_s_axi_ram
generic map (
     MEM_STYLE  => "auto",
     MEM_TYPE   => "S2P",
     BYTE_WIDTH => 8,
     WIDTH      => 32,
     BYTES      => 4,
     DEPTH      => 4,
     AWIDTH     => log2(4))
port map (
     clk0       => ACLK,
     address0   => int_spikes_address0,
     ce0        => int_spikes_ce0,
     we0        => int_spikes_be0,
     d0         => int_spikes_d0,
     q0         => open,
     clk1       => ACLK,
     address1   => int_spikes_address1,
     ce1        => int_spikes_ce1,
     we1        => (others=>'0'),
     d1         => (others=>'0'),
     q1         => int_spikes_q1);
-- int_wfc
int_wfc : snn_top_control_s_axi_ram
generic map (
     MEM_STYLE  => "auto",
     MEM_TYPE   => "2P",
     BYTE_WIDTH => 8,
     WIDTH      => 32,
     BYTES      => 4,
     DEPTH      => 480,
     AWIDTH     => log2(480))
port map (
     clk0       => ACLK,
     address0   => int_wfc_address0,
     ce0        => int_wfc_ce0,
     we0        => (others=>'0'),
     d0         => (others=>'0'),
     q0         => int_wfc_q0,
     clk1       => ACLK,
     address1   => int_wfc_address1,
     ce1        => int_wfc_ce1,
     we1        => int_wfc_be1,
     d1         => int_wfc_d1,
     q1         => int_wfc_q1);
-- int_x
int_x : snn_top_control_s_axi_ram
generic map (
     MEM_STYLE  => "auto",
     MEM_TYPE   => "2P",
     BYTE_WIDTH => 8,
     WIDTH      => 32,
     BYTES      => 4,
     DEPTH      => 624,
     AWIDTH     => log2(624))
port map (
     clk0       => ACLK,
     address0   => int_x_address0,
     ce0        => int_x_ce0,
     we0        => (others=>'0'),
     d0         => (others=>'0'),
     q0         => int_x_q0,
     clk1       => ACLK,
     address1   => int_x_address1,
     ce1        => int_x_ce1,
     we1        => int_x_be1,
     d1         => int_x_d1,
     q1         => int_x_q1);
-- int_w1
int_w1 : snn_top_control_s_axi_ram
generic map (
     MEM_STYLE  => "auto",
     MEM_TYPE   => "2P",
     BYTE_WIDTH => 8,
     WIDTH      => 32,
     BYTES      => 4,
     DEPTH      => 1008,
     AWIDTH     => log2(1008))
port map (
     clk0       => ACLK,
     address0   => int_w1_address0,
     ce0        => int_w1_ce0,
     we0        => (others=>'0'),
     d0         => (others=>'0'),
     q0         => int_w1_q0,
     clk1       => ACLK,
     address1   => int_w1_address1,
     ce1        => int_w1_ce1,
     we1        => int_w1_be1,
     d1         => int_w1_d1,
     q1         => int_w1_q1);
-- int_w2
int_w2 : snn_top_control_s_axi_ram
generic map (
     MEM_STYLE  => "auto",
     MEM_TYPE   => "2P",
     BYTE_WIDTH => 8,
     WIDTH      => 32,
     BYTES      => 4,
     DEPTH      => 2688,
     AWIDTH     => log2(2688))
port map (
     clk0       => ACLK,
     address0   => int_w2_address0,
     ce0        => int_w2_ce0,
     we0        => (others=>'0'),
     d0         => (others=>'0'),
     q0         => int_w2_q0,
     clk1       => ACLK,
     address1   => int_w2_address1,
     ce1        => int_w2_ce1,
     we1        => int_w2_be1,
     d1         => int_w2_d1,
     q1         => int_w2_q1);
-- int_w3
int_w3 : snn_top_control_s_axi_ram
generic map (
     MEM_STYLE  => "auto",
     MEM_TYPE   => "2P",
     BYTE_WIDTH => 8,
     WIDTH      => 32,
     BYTES      => 4,
     DEPTH      => 3584,
     AWIDTH     => log2(3584))
port map (
     clk0       => ACLK,
     address0   => int_w3_address0,
     ce0        => int_w3_ce0,
     we0        => (others=>'0'),
     d0         => (others=>'0'),
     q0         => int_w3_q0,
     clk1       => ACLK,
     address1   => int_w3_address1,
     ce1        => int_w3_ce1,
     we1        => int_w3_be1,
     d1         => int_w3_d1,
     q1         => int_w3_q1);


-- ----------------------- AXI WRITE ---------------------
    AWREADY_t <=  '1' when wstate = wridle else '0';
    AWREADY   <=  AWREADY_t;
    WREADY_t  <=  '1' when wstate = wrdata and ar_hs = '0' else '0';
    WREADY    <=  WREADY_t;
    BVALID_t  <=  '1' when wstate = wrresp else '0';
    BVALID    <=  BVALID_t;
    BRESP     <=  "00";  -- OKAY
    wmask     <=  (31 downto 24 => WSTRB(3), 23 downto 16 => WSTRB(2), 15 downto 8 => WSTRB(1), 7 downto 0 => WSTRB(0));
    aw_hs     <=  AWVALID and AWREADY_t;
    w_hs      <=  WVALID and WREADY_t;

    -- write FSM
    process (ACLK)
    begin
        if (ACLK'event and ACLK = '1') then
            if (ARESET = '1') then
                wstate <= wrreset;
            elsif (ACLK_EN = '1') then
                wstate <= wnext;
            end if;
        end if;
    end process;

    process (wstate, AWVALID, w_hs, BREADY, BVALID_t)
    begin
        case (wstate) is
        when wridle =>
            if (AWVALID = '1') then
                wnext <= wrdata;
            else
                wnext <= wridle;
            end if;
        when wrdata =>
            if (w_hs = '1') then
                wnext <= wrresp;
            else
                wnext <= wrdata;
            end if;
        when wrresp =>
            if (BREADY = '1' and BVALID_t = '1') then
                wnext <= wridle;
            else
                wnext <= wrresp;
            end if;
        when others =>
            wnext <= wridle;
        end case;
    end process;

    waddr_proc : process (ACLK)
    begin
        if (ACLK'event and ACLK = '1') then
            if (ACLK_EN = '1') then
                if (aw_hs = '1') then
                    waddr <= UNSIGNED(AWADDR(ADDR_BITS-1 downto 2) & (1 downto 0 => '0'));
                end if;
            end if;
        end if;
    end process;

-- ----------------------- AXI READ ----------------------
    ARREADY_t <= '1' when (rstate = rdidle) else '0';
    ARREADY <= ARREADY_t;
    RDATA   <= STD_LOGIC_VECTOR(rdata_data);
    RRESP   <= "00";  -- OKAY
    RVALID_t  <= '1' when (rstate = rddata) and (int_bfc_read = '0') and (int_scores_read = '0') and (int_b1_read = '0') and (int_b2_read = '0') and (int_b3_read = '0') and (int_spikes_read = '0') and (int_wfc_read = '0') and (int_x_read = '0') and (int_w1_read = '0') and (int_w2_read = '0') and (int_w3_read = '0') else '0';
    RVALID    <= RVALID_t;
    ar_hs   <= ARVALID and ARREADY_t;
    raddr   <= UNSIGNED(ARADDR(ADDR_BITS-1 downto 0));

    -- read FSM
    process (ACLK)
    begin
        if (ACLK'event and ACLK = '1') then
            if (ARESET = '1') then
                rstate <= rdreset;
            elsif (ACLK_EN = '1') then
                rstate <= rnext;
            end if;
        end if;
    end process;

    process (rstate, ARVALID, RREADY, RVALID_t)
    begin
        case (rstate) is
        when rdidle =>
            if (ARVALID = '1') then
                rnext <= rddata;
            else
                rnext <= rdidle;
            end if;
        when rddata =>
            if (RREADY = '1' and RVALID_t = '1') then
                rnext <= rdidle;
            else
                rnext <= rddata;
            end if;
        when others =>
            rnext <= rdidle;
        end case;
    end process;

    rdata_proc : process (ACLK)
    begin
        if (ACLK'event and ACLK = '1') then
            if (ACLK_EN = '1') then
                if (ar_hs = '1') then
                    rdata_data <= (others => '0');
                    case (TO_INTEGER(raddr)) is
                    when ADDR_AP_CTRL =>
                        rdata_data(9) <= int_interrupt;
                        rdata_data(7) <= int_auto_restart;
                        rdata_data(3) <= int_ap_ready;
                        rdata_data(2) <= int_ap_idle;
                        rdata_data(1) <= int_task_ap_done;
                        rdata_data(0) <= int_ap_start;
                    when ADDR_GIE =>
                        rdata_data(0) <= int_gie;
                    when ADDR_IER =>
                        rdata_data(1 downto 0) <= int_ier;
                    when ADDR_ISR =>
                        rdata_data(1 downto 0) <= int_isr;
                    when ADDR_SHIFT1_DATA_0 =>
                        rdata_data <= RESIZE(int_shift1(31 downto 0), 32);
                    when ADDR_TH1_DATA_0 =>
                        rdata_data <= RESIZE(int_th1(31 downto 0), 32);
                    when ADDR_SHIFT2_DATA_0 =>
                        rdata_data <= RESIZE(int_shift2(31 downto 0), 32);
                    when ADDR_TH2_DATA_0 =>
                        rdata_data <= RESIZE(int_th2(31 downto 0), 32);
                    when ADDR_SHIFT3_DATA_0 =>
                        rdata_data <= RESIZE(int_shift3(31 downto 0), 32);
                    when ADDR_TH3_DATA_0 =>
                        rdata_data <= RESIZE(int_th3(31 downto 0), 32);
                    when ADDR_PRED_R_DATA_0 =>
                        rdata_data <= RESIZE(int_pred_r(31 downto 0), 32);
                    when ADDR_PRED_R_CTRL =>
                        rdata_data(0) <= int_pred_r_ap_vld;
                    when others =>
                        NULL;
                    end case;
                elsif (int_bfc_read = '1') then
                    rdata_data <= RESIZE(int_bfc_q1, 32);
                elsif (int_scores_read = '1') then
                    rdata_data <= RESIZE(int_scores_q1, 32);
                elsif (int_b1_read = '1') then
                    rdata_data <= RESIZE(int_b1_q1, 32);
                elsif (int_b2_read = '1') then
                    rdata_data <= RESIZE(int_b2_q1, 32);
                elsif (int_b3_read = '1') then
                    rdata_data <= RESIZE(int_b3_q1, 32);
                elsif (int_spikes_read = '1') then
                    rdata_data <= RESIZE(int_spikes_q1, 32);
                elsif (int_wfc_read = '1') then
                    rdata_data <= RESIZE(int_wfc_q1, 32);
                elsif (int_x_read = '1') then
                    rdata_data <= RESIZE(int_x_q1, 32);
                elsif (int_w1_read = '1') then
                    rdata_data <= RESIZE(int_w1_q1, 32);
                elsif (int_w2_read = '1') then
                    rdata_data <= RESIZE(int_w2_q1, 32);
                elsif (int_w3_read = '1') then
                    rdata_data <= RESIZE(int_w3_q1, 32);
                end if;
            end if;
        end if;
    end process;

-- ----------------------- Register logic ----------------
    interrupt            <= int_interrupt;
    ap_start             <= int_ap_start;
    task_ap_done         <= (ap_done and not auto_restart_status) or auto_restart_done;
    task_ap_ready        <= ap_ready and not int_auto_restart;
    auto_restart_done    <= auto_restart_status and (ap_idle and not int_ap_idle);
    shift1               <= STD_LOGIC_VECTOR(int_shift1);
    th1                  <= STD_LOGIC_VECTOR(int_th1);
    shift2               <= STD_LOGIC_VECTOR(int_shift2);
    th2                  <= STD_LOGIC_VECTOR(int_th2);
    shift3               <= STD_LOGIC_VECTOR(int_shift3);
    th3                  <= STD_LOGIC_VECTOR(int_th3);

    process (ACLK)
    begin
        if (ACLK'event and ACLK = '1') then
            if (ARESET = '1') then
                int_interrupt <= '0';
            elsif (ACLK_EN = '1') then
                if (int_gie = '1' and (int_isr(0) or int_isr(1)) = '1') then
                    int_interrupt <= '1';
                else
                    int_interrupt <= '0';
                end if;
            end if;
        end if;
    end process;

    process (ACLK)
    begin
        if (ACLK'event and ACLK = '1') then
            if (ARESET = '1') then
                int_ap_start <= '0';
            elsif (ACLK_EN = '1') then
                if (w_hs = '1' and waddr = ADDR_AP_CTRL and WSTRB(0) = '1' and WDATA(0) = '1') then
                    int_ap_start <= '1';
                elsif (ap_ready = '1') then
                    int_ap_start <= int_auto_restart; -- clear on handshake/auto restart
                end if;
            end if;
        end if;
    end process;

    process (ACLK)
    begin
        if (ACLK'event and ACLK = '1') then
            if (ARESET = '1') then
                int_ap_done <= '0';
            elsif (ACLK_EN = '1') then
                if (true) then
                    int_ap_done <= ap_done;
                end if;
            end if;
        end if;
    end process;

    process (ACLK)
    begin
        if (ACLK'event and ACLK = '1') then
            if (ARESET = '1') then
                int_task_ap_done <= '0';
            elsif (ACLK_EN = '1') then
                if (task_ap_done = '1') then
                    int_task_ap_done <= '1';
                elsif (ar_hs = '1' and raddr = ADDR_AP_CTRL) then
                    int_task_ap_done <= '0'; -- clear on read
                end if;
            end if;
        end if;
    end process;

    process (ACLK)
    begin
        if (ACLK'event and ACLK = '1') then
            if (ARESET = '1') then
                int_ap_idle <= '0';
            elsif (ACLK_EN = '1') then
                if (true) then
                    int_ap_idle <= ap_idle;
                end if;
            end if;
        end if;
    end process;

    process (ACLK)
    begin
        if (ACLK'event and ACLK = '1') then
            if (ARESET = '1') then
                int_ap_ready <= '0';
            elsif (ACLK_EN = '1') then
                if (task_ap_ready = '1') then
                    int_ap_ready <= '1';
                elsif (ar_hs = '1' and raddr = ADDR_AP_CTRL) then
                    int_ap_ready <= '0';
                end if;
            end if;
        end if;
    end process;

    process (ACLK)
    begin
        if (ACLK'event and ACLK = '1') then
            if (ARESET = '1') then
                int_auto_restart <= '0';
            elsif (ACLK_EN = '1') then
                if (w_hs = '1' and waddr = ADDR_AP_CTRL and WSTRB(0) = '1') then
                    int_auto_restart <= WDATA(7);
                end if;
            end if;
        end if;
    end process;

    process (ACLK)
    begin
        if (ACLK'event and ACLK = '1') then
            if (ARESET = '1') then
                auto_restart_status <= '0';
            elsif (ACLK_EN = '1') then
                if (int_auto_restart = '1') then
                    auto_restart_status <= '1';
                elsif (ap_idle = '1') then
                    auto_restart_status <= '0';
                end if;
            end if;
        end if;
    end process;

    process (ACLK)
    begin
        if (ACLK'event and ACLK = '1') then
            if (ARESET = '1') then
                int_gie <= '0';
            elsif (ACLK_EN = '1') then
                if (w_hs = '1' and waddr = ADDR_GIE and WSTRB(0) = '1') then
                    int_gie <= WDATA(0);
                end if;
            end if;
        end if;
    end process;

    process (ACLK)
    begin
        if (ACLK'event and ACLK = '1') then
            if (ARESET = '1') then
                int_ier <= (others=>'0');
            elsif (ACLK_EN = '1') then
                if (w_hs = '1' and waddr = ADDR_IER and WSTRB(0) = '1') then
                    int_ier <= UNSIGNED(WDATA(1 downto 0));
                end if;
            end if;
        end if;
    end process;

    process (ACLK)
    begin
        if (ACLK'event and ACLK = '1') then
            if (ARESET = '1') then
                int_isr(0) <= '0';
            elsif (ACLK_EN = '1') then
                if (int_ier(0) = '1' and ap_done = '1') then
                    int_isr(0) <= '1';
                elsif (w_hs = '1' and waddr = ADDR_ISR and WSTRB(0) = '1') then
                    int_isr(0) <= int_isr(0) xor WDATA(0); -- toggle on write
                end if;
            end if;
        end if;
    end process;

    process (ACLK)
    begin
        if (ACLK'event and ACLK = '1') then
            if (ARESET = '1') then
                int_isr(1) <= '0';
            elsif (ACLK_EN = '1') then
                if (int_ier(1) = '1' and ap_ready = '1') then
                    int_isr(1) <= '1';
                elsif (w_hs = '1' and waddr = ADDR_ISR and WSTRB(0) = '1') then
                    int_isr(1) <= int_isr(1) xor WDATA(1); -- toggle on write
                end if;
            end if;
        end if;
    end process;

    process (ACLK)
    begin
        if (ACLK'event and ACLK = '1') then
            if (ARESET = '1') then
                int_shift1(31 downto 0) <= (others => '0');
            elsif (ACLK_EN = '1') then
                if (w_hs = '1' and waddr = ADDR_SHIFT1_DATA_0) then
                    int_shift1(31 downto 0) <= (UNSIGNED(WDATA(31 downto 0)) and wmask(31 downto 0)) or ((not wmask(31 downto 0)) and int_shift1(31 downto 0));
                end if;
            end if;
        end if;
    end process;

    process (ACLK)
    begin
        if (ACLK'event and ACLK = '1') then
            if (ARESET = '1') then
                int_th1(31 downto 0) <= (others => '0');
            elsif (ACLK_EN = '1') then
                if (w_hs = '1' and waddr = ADDR_TH1_DATA_0) then
                    int_th1(31 downto 0) <= (UNSIGNED(WDATA(31 downto 0)) and wmask(31 downto 0)) or ((not wmask(31 downto 0)) and int_th1(31 downto 0));
                end if;
            end if;
        end if;
    end process;

    process (ACLK)
    begin
        if (ACLK'event and ACLK = '1') then
            if (ARESET = '1') then
                int_shift2(31 downto 0) <= (others => '0');
            elsif (ACLK_EN = '1') then
                if (w_hs = '1' and waddr = ADDR_SHIFT2_DATA_0) then
                    int_shift2(31 downto 0) <= (UNSIGNED(WDATA(31 downto 0)) and wmask(31 downto 0)) or ((not wmask(31 downto 0)) and int_shift2(31 downto 0));
                end if;
            end if;
        end if;
    end process;

    process (ACLK)
    begin
        if (ACLK'event and ACLK = '1') then
            if (ARESET = '1') then
                int_th2(31 downto 0) <= (others => '0');
            elsif (ACLK_EN = '1') then
                if (w_hs = '1' and waddr = ADDR_TH2_DATA_0) then
                    int_th2(31 downto 0) <= (UNSIGNED(WDATA(31 downto 0)) and wmask(31 downto 0)) or ((not wmask(31 downto 0)) and int_th2(31 downto 0));
                end if;
            end if;
        end if;
    end process;

    process (ACLK)
    begin
        if (ACLK'event and ACLK = '1') then
            if (ARESET = '1') then
                int_shift3(31 downto 0) <= (others => '0');
            elsif (ACLK_EN = '1') then
                if (w_hs = '1' and waddr = ADDR_SHIFT3_DATA_0) then
                    int_shift3(31 downto 0) <= (UNSIGNED(WDATA(31 downto 0)) and wmask(31 downto 0)) or ((not wmask(31 downto 0)) and int_shift3(31 downto 0));
                end if;
            end if;
        end if;
    end process;

    process (ACLK)
    begin
        if (ACLK'event and ACLK = '1') then
            if (ARESET = '1') then
                int_th3(31 downto 0) <= (others => '0');
            elsif (ACLK_EN = '1') then
                if (w_hs = '1' and waddr = ADDR_TH3_DATA_0) then
                    int_th3(31 downto 0) <= (UNSIGNED(WDATA(31 downto 0)) and wmask(31 downto 0)) or ((not wmask(31 downto 0)) and int_th3(31 downto 0));
                end if;
            end if;
        end if;
    end process;

    process (ACLK)
    begin
        if (ACLK'event and ACLK = '1') then
            if (ARESET = '1') then
                int_pred_r <= (others => '0');
            elsif (ACLK_EN = '1') then
                if (pred_r_ap_vld = '1') then
                    int_pred_r <= UNSIGNED(pred_r);
                end if;
            end if;
        end if;
    end process;

    process (ACLK)
    begin
        if (ACLK'event and ACLK = '1') then
            if (ARESET = '1') then
                int_pred_r_ap_vld <= '0';
            elsif (ACLK_EN = '1') then
                if (pred_r_ap_vld = '1') then
                    int_pred_r_ap_vld <= '1';
                elsif (ar_hs = '1' and raddr = ADDR_PRED_R_CTRL) then
                    int_pred_r_ap_vld <= '0'; -- clear on read
                end if;
            end if;
        end if;
    end process;


-- ----------------------- Memory logic ------------------
    -- bfc
    int_bfc_address0     <= RESIZE(UNSIGNED(bfc_address0), 3);
    int_bfc_ce0          <= bfc_ce0;
    bfc_q0               <= STD_LOGIC_VECTOR(RESIZE(int_bfc_q0, 32));
    int_bfc_address1     <= raddr(4 downto 2) when ar_hs = '1' else waddr(4 downto 2);
    int_bfc_ce1          <= '1' when ar_hs = '1' or (int_bfc_write = '1' and WVALID  = '1') else '0';
    int_bfc_we1          <= '1' when int_bfc_write = '1' and w_hs = '1' else '0';
    int_bfc_be1          <= UNSIGNED(WSTRB) when int_bfc_we1 = '1' else (others=>'0');
    int_bfc_d1           <= UNSIGNED(WDATA);
    -- scores
    int_scores_address0  <= RESIZE(UNSIGNED(scores_address0), 3);
    int_scores_ce0       <= scores_ce0;
    int_scores_be0       <= (others => scores_we0);
    int_scores_d0        <= RESIZE(UNSIGNED(scores_d0), 32);
    int_scores_address1  <= raddr(4 downto 2);
    int_scores_ce1       <= '1' when ar_hs = '1' else '0';
    -- b1
    int_b1_address0      <= RESIZE(UNSIGNED(b1_address0), 5);
    int_b1_ce0           <= b1_ce0;
    b1_q0                <= STD_LOGIC_VECTOR(RESIZE(int_b1_q0, 32));
    int_b1_address1      <= raddr(6 downto 2) when ar_hs = '1' else waddr(6 downto 2);
    int_b1_ce1           <= '1' when ar_hs = '1' or (int_b1_write = '1' and WVALID  = '1') else '0';
    int_b1_we1           <= '1' when int_b1_write = '1' and w_hs = '1' else '0';
    int_b1_be1           <= UNSIGNED(WSTRB) when int_b1_we1 = '1' else (others=>'0');
    int_b1_d1            <= UNSIGNED(WDATA);
    -- b2
    int_b2_address0      <= RESIZE(UNSIGNED(b2_address0), 5);
    int_b2_ce0           <= b2_ce0;
    b2_q0                <= STD_LOGIC_VECTOR(RESIZE(int_b2_q0, 32));
    int_b2_address1      <= raddr(6 downto 2) when ar_hs = '1' else waddr(6 downto 2);
    int_b2_ce1           <= '1' when ar_hs = '1' or (int_b2_write = '1' and WVALID  = '1') else '0';
    int_b2_we1           <= '1' when int_b2_write = '1' and w_hs = '1' else '0';
    int_b2_be1           <= UNSIGNED(WSTRB) when int_b2_we1 = '1' else (others=>'0');
    int_b2_d1            <= UNSIGNED(WDATA);
    -- b3
    int_b3_address0      <= RESIZE(UNSIGNED(b3_address0), 5);
    int_b3_ce0           <= b3_ce0;
    b3_q0                <= STD_LOGIC_VECTOR(RESIZE(int_b3_q0, 32));
    int_b3_address1      <= raddr(6 downto 2) when ar_hs = '1' else waddr(6 downto 2);
    int_b3_ce1           <= '1' when ar_hs = '1' or (int_b3_write = '1' and WVALID  = '1') else '0';
    int_b3_we1           <= '1' when int_b3_write = '1' and w_hs = '1' else '0';
    int_b3_be1           <= UNSIGNED(WSTRB) when int_b3_we1 = '1' else (others=>'0');
    int_b3_d1            <= UNSIGNED(WDATA);
    -- spikes
    int_spikes_address0  <= RESIZE(UNSIGNED(spikes_address0), 2);
    int_spikes_ce0       <= spikes_ce0;
    int_spikes_be0       <= (others => spikes_we0);
    int_spikes_d0        <= RESIZE(UNSIGNED(spikes_d0), 32);
    int_spikes_address1  <= raddr(3 downto 2);
    int_spikes_ce1       <= '1' when ar_hs = '1' else '0';
    -- wfc
    int_wfc_address0     <= RESIZE(SHIFT_RIGHT(UNSIGNED(wfc_address0), 1), 9);
    int_wfc_ce0          <= wfc_ce0;
    wfc_q0               <= STD_LOGIC_VECTOR(RESIZE(SHIFT_RIGHT(int_wfc_q0, TO_INTEGER(int_wfc_shift0) * 16), 16));
    int_wfc_address1     <= raddr(10 downto 2) when ar_hs = '1' else waddr(10 downto 2);
    int_wfc_ce1          <= '1' when ar_hs = '1' or (int_wfc_write = '1' and WVALID  = '1') else '0';
    int_wfc_we1          <= '1' when int_wfc_write = '1' and w_hs = '1' else '0';
    int_wfc_be1          <= UNSIGNED(WSTRB) when int_wfc_we1 = '1' else (others=>'0');
    int_wfc_d1           <= UNSIGNED(WDATA);
    wfc_shift0           <= RESIZE(UNSIGNED(wfc_address0(0 downto 0)), 1);
    -- x
    int_x_address0       <= RESIZE(SHIFT_RIGHT(UNSIGNED(x_address0), 2), 10);
    int_x_ce0            <= x_ce0;
    x_q0                 <= STD_LOGIC_VECTOR(RESIZE(SHIFT_RIGHT(int_x_q0, TO_INTEGER(int_x_shift0) * 8), 8));
    int_x_address1       <= raddr(11 downto 2) when ar_hs = '1' else waddr(11 downto 2);
    int_x_ce1            <= '1' when ar_hs = '1' or (int_x_write = '1' and WVALID  = '1') else '0';
    int_x_we1            <= '1' when int_x_write = '1' and w_hs = '1' else '0';
    int_x_be1            <= UNSIGNED(WSTRB) when int_x_we1 = '1' else (others=>'0');
    int_x_d1             <= UNSIGNED(WDATA);
    x_shift0             <= RESIZE(UNSIGNED(x_address0(1 downto 0)), 2);
    -- w1
    int_w1_address0      <= RESIZE(SHIFT_RIGHT(UNSIGNED(w1_address0), 1), 10);
    int_w1_ce0           <= w1_ce0;
    w1_q0                <= STD_LOGIC_VECTOR(RESIZE(SHIFT_RIGHT(int_w1_q0, TO_INTEGER(int_w1_shift0) * 16), 16));
    int_w1_address1      <= raddr(11 downto 2) when ar_hs = '1' else waddr(11 downto 2);
    int_w1_ce1           <= '1' when ar_hs = '1' or (int_w1_write = '1' and WVALID  = '1') else '0';
    int_w1_we1           <= '1' when int_w1_write = '1' and w_hs = '1' else '0';
    int_w1_be1           <= UNSIGNED(WSTRB) when int_w1_we1 = '1' else (others=>'0');
    int_w1_d1            <= UNSIGNED(WDATA);
    w1_shift0            <= RESIZE(UNSIGNED(w1_address0(0 downto 0)), 1);
    -- w2
    int_w2_address0      <= RESIZE(SHIFT_RIGHT(UNSIGNED(w2_address0), 1), 12);
    int_w2_ce0           <= w2_ce0;
    w2_q0                <= STD_LOGIC_VECTOR(RESIZE(SHIFT_RIGHT(int_w2_q0, TO_INTEGER(int_w2_shift0) * 16), 16));
    int_w2_address1      <= raddr(13 downto 2) when ar_hs = '1' else waddr(13 downto 2);
    int_w2_ce1           <= '1' when ar_hs = '1' or (int_w2_write = '1' and WVALID  = '1') else '0';
    int_w2_we1           <= '1' when int_w2_write = '1' and w_hs = '1' else '0';
    int_w2_be1           <= UNSIGNED(WSTRB) when int_w2_we1 = '1' else (others=>'0');
    int_w2_d1            <= UNSIGNED(WDATA);
    w2_shift0            <= RESIZE(UNSIGNED(w2_address0(0 downto 0)), 1);
    -- w3
    int_w3_address0      <= RESIZE(SHIFT_RIGHT(UNSIGNED(w3_address0), 1), 12);
    int_w3_ce0           <= w3_ce0;
    w3_q0                <= STD_LOGIC_VECTOR(RESIZE(SHIFT_RIGHT(int_w3_q0, TO_INTEGER(int_w3_shift0) * 16), 16));
    int_w3_address1      <= raddr(13 downto 2) when ar_hs = '1' else waddr(13 downto 2);
    int_w3_ce1           <= '1' when ar_hs = '1' or (int_w3_write = '1' and WVALID  = '1') else '0';
    int_w3_we1           <= '1' when int_w3_write = '1' and w_hs = '1' else '0';
    int_w3_be1           <= UNSIGNED(WSTRB) when int_w3_we1 = '1' else (others=>'0');
    int_w3_d1            <= UNSIGNED(WDATA);
    w3_shift0            <= RESIZE(UNSIGNED(w3_address0(0 downto 0)), 1);

    process (ACLK)
    begin
        if (ACLK'event and ACLK = '1') then
            if (ARESET = '1') then
                int_bfc_read <= '0';
            elsif (ACLK_EN = '1') then
                if (ar_hs = '1' and raddr >= ADDR_BFC_BASE and raddr <= ADDR_BFC_HIGH) then
                    int_bfc_read <= '1';
                else
                    int_bfc_read <= '0';
                end if;
            end if;
        end if;
    end process;

    process (ACLK)
    begin
        if (ACLK'event and ACLK = '1') then
            if (ARESET = '1') then
                int_bfc_write <= '0';
            elsif (ACLK_EN = '1') then
                if (aw_hs = '1' and UNSIGNED(AWADDR(ADDR_BITS-1 downto 0)) >= ADDR_BFC_BASE and UNSIGNED(AWADDR(ADDR_BITS-1 downto 0)) <= ADDR_BFC_HIGH) then
                    int_bfc_write <= '1';
                elsif (w_hs = '1') then
                    int_bfc_write <= '0';
                end if;
            end if;
        end if;
    end process;

    process (ACLK)
    begin
        if (ACLK'event and ACLK = '1') then
            if (ARESET = '1') then
                int_scores_read <= '0';
            elsif (ACLK_EN = '1') then
                if (ar_hs = '1' and raddr >= ADDR_SCORES_BASE and raddr <= ADDR_SCORES_HIGH) then
                    int_scores_read <= '1';
                else
                    int_scores_read <= '0';
                end if;
            end if;
        end if;
    end process;

    process (ACLK)
    begin
        if (ACLK'event and ACLK = '1') then
            if (ARESET = '1') then
                int_b1_read <= '0';
            elsif (ACLK_EN = '1') then
                if (ar_hs = '1' and raddr >= ADDR_B1_BASE and raddr <= ADDR_B1_HIGH) then
                    int_b1_read <= '1';
                else
                    int_b1_read <= '0';
                end if;
            end if;
        end if;
    end process;

    process (ACLK)
    begin
        if (ACLK'event and ACLK = '1') then
            if (ARESET = '1') then
                int_b1_write <= '0';
            elsif (ACLK_EN = '1') then
                if (aw_hs = '1' and UNSIGNED(AWADDR(ADDR_BITS-1 downto 0)) >= ADDR_B1_BASE and UNSIGNED(AWADDR(ADDR_BITS-1 downto 0)) <= ADDR_B1_HIGH) then
                    int_b1_write <= '1';
                elsif (w_hs = '1') then
                    int_b1_write <= '0';
                end if;
            end if;
        end if;
    end process;

    process (ACLK)
    begin
        if (ACLK'event and ACLK = '1') then
            if (ARESET = '1') then
                int_b2_read <= '0';
            elsif (ACLK_EN = '1') then
                if (ar_hs = '1' and raddr >= ADDR_B2_BASE and raddr <= ADDR_B2_HIGH) then
                    int_b2_read <= '1';
                else
                    int_b2_read <= '0';
                end if;
            end if;
        end if;
    end process;

    process (ACLK)
    begin
        if (ACLK'event and ACLK = '1') then
            if (ARESET = '1') then
                int_b2_write <= '0';
            elsif (ACLK_EN = '1') then
                if (aw_hs = '1' and UNSIGNED(AWADDR(ADDR_BITS-1 downto 0)) >= ADDR_B2_BASE and UNSIGNED(AWADDR(ADDR_BITS-1 downto 0)) <= ADDR_B2_HIGH) then
                    int_b2_write <= '1';
                elsif (w_hs = '1') then
                    int_b2_write <= '0';
                end if;
            end if;
        end if;
    end process;

    process (ACLK)
    begin
        if (ACLK'event and ACLK = '1') then
            if (ARESET = '1') then
                int_b3_read <= '0';
            elsif (ACLK_EN = '1') then
                if (ar_hs = '1' and raddr >= ADDR_B3_BASE and raddr <= ADDR_B3_HIGH) then
                    int_b3_read <= '1';
                else
                    int_b3_read <= '0';
                end if;
            end if;
        end if;
    end process;

    process (ACLK)
    begin
        if (ACLK'event and ACLK = '1') then
            if (ARESET = '1') then
                int_b3_write <= '0';
            elsif (ACLK_EN = '1') then
                if (aw_hs = '1' and UNSIGNED(AWADDR(ADDR_BITS-1 downto 0)) >= ADDR_B3_BASE and UNSIGNED(AWADDR(ADDR_BITS-1 downto 0)) <= ADDR_B3_HIGH) then
                    int_b3_write <= '1';
                elsif (w_hs = '1') then
                    int_b3_write <= '0';
                end if;
            end if;
        end if;
    end process;

    process (ACLK)
    begin
        if (ACLK'event and ACLK = '1') then
            if (ARESET = '1') then
                int_spikes_read <= '0';
            elsif (ACLK_EN = '1') then
                if (ar_hs = '1' and raddr >= ADDR_SPIKES_BASE and raddr <= ADDR_SPIKES_HIGH) then
                    int_spikes_read <= '1';
                else
                    int_spikes_read <= '0';
                end if;
            end if;
        end if;
    end process;

    process (ACLK)
    begin
        if (ACLK'event and ACLK = '1') then
            if (ARESET = '1') then
                int_wfc_read <= '0';
            elsif (ACLK_EN = '1') then
                if (ar_hs = '1' and raddr >= ADDR_WFC_BASE and raddr <= ADDR_WFC_HIGH) then
                    int_wfc_read <= '1';
                else
                    int_wfc_read <= '0';
                end if;
            end if;
        end if;
    end process;

    process (ACLK)
    begin
        if (ACLK'event and ACLK = '1') then
            if (ARESET = '1') then
                int_wfc_write <= '0';
            elsif (ACLK_EN = '1') then
                if (aw_hs = '1' and UNSIGNED(AWADDR(ADDR_BITS-1 downto 0)) >= ADDR_WFC_BASE and UNSIGNED(AWADDR(ADDR_BITS-1 downto 0)) <= ADDR_WFC_HIGH) then
                    int_wfc_write <= '1';
                elsif (w_hs = '1') then
                    int_wfc_write <= '0';
                end if;
            end if;
        end if;
    end process;

    process (ACLK)
    begin
        if (ACLK'event and ACLK = '1') then
            if (ARESET = '1') then
                int_wfc_shift0 <= (others=>'0');
            elsif (ACLK_EN = '1') then
                if (wfc_ce0 = '1') then
                    int_wfc_shift0 <= wfc_shift0;
                end if;
            end if;
        end if;
    end process;

    process (ACLK)
    begin
        if (ACLK'event and ACLK = '1') then
            if (ARESET = '1') then
                int_x_read <= '0';
            elsif (ACLK_EN = '1') then
                if (ar_hs = '1' and raddr >= ADDR_X_BASE and raddr <= ADDR_X_HIGH) then
                    int_x_read <= '1';
                else
                    int_x_read <= '0';
                end if;
            end if;
        end if;
    end process;

    process (ACLK)
    begin
        if (ACLK'event and ACLK = '1') then
            if (ARESET = '1') then
                int_x_write <= '0';
            elsif (ACLK_EN = '1') then
                if (aw_hs = '1' and UNSIGNED(AWADDR(ADDR_BITS-1 downto 0)) >= ADDR_X_BASE and UNSIGNED(AWADDR(ADDR_BITS-1 downto 0)) <= ADDR_X_HIGH) then
                    int_x_write <= '1';
                elsif (w_hs = '1') then
                    int_x_write <= '0';
                end if;
            end if;
        end if;
    end process;

    process (ACLK)
    begin
        if (ACLK'event and ACLK = '1') then
            if (ARESET = '1') then
                int_x_shift0 <= (others=>'0');
            elsif (ACLK_EN = '1') then
                if (x_ce0 = '1') then
                    int_x_shift0 <= x_shift0;
                end if;
            end if;
        end if;
    end process;

    process (ACLK)
    begin
        if (ACLK'event and ACLK = '1') then
            if (ARESET = '1') then
                int_w1_read <= '0';
            elsif (ACLK_EN = '1') then
                if (ar_hs = '1' and raddr >= ADDR_W1_BASE and raddr <= ADDR_W1_HIGH) then
                    int_w1_read <= '1';
                else
                    int_w1_read <= '0';
                end if;
            end if;
        end if;
    end process;

    process (ACLK)
    begin
        if (ACLK'event and ACLK = '1') then
            if (ARESET = '1') then
                int_w1_write <= '0';
            elsif (ACLK_EN = '1') then
                if (aw_hs = '1' and UNSIGNED(AWADDR(ADDR_BITS-1 downto 0)) >= ADDR_W1_BASE and UNSIGNED(AWADDR(ADDR_BITS-1 downto 0)) <= ADDR_W1_HIGH) then
                    int_w1_write <= '1';
                elsif (w_hs = '1') then
                    int_w1_write <= '0';
                end if;
            end if;
        end if;
    end process;

    process (ACLK)
    begin
        if (ACLK'event and ACLK = '1') then
            if (ARESET = '1') then
                int_w1_shift0 <= (others=>'0');
            elsif (ACLK_EN = '1') then
                if (w1_ce0 = '1') then
                    int_w1_shift0 <= w1_shift0;
                end if;
            end if;
        end if;
    end process;

    process (ACLK)
    begin
        if (ACLK'event and ACLK = '1') then
            if (ARESET = '1') then
                int_w2_read <= '0';
            elsif (ACLK_EN = '1') then
                if (ar_hs = '1' and raddr >= ADDR_W2_BASE and raddr <= ADDR_W2_HIGH) then
                    int_w2_read <= '1';
                else
                    int_w2_read <= '0';
                end if;
            end if;
        end if;
    end process;

    process (ACLK)
    begin
        if (ACLK'event and ACLK = '1') then
            if (ARESET = '1') then
                int_w2_write <= '0';
            elsif (ACLK_EN = '1') then
                if (aw_hs = '1' and UNSIGNED(AWADDR(ADDR_BITS-1 downto 0)) >= ADDR_W2_BASE and UNSIGNED(AWADDR(ADDR_BITS-1 downto 0)) <= ADDR_W2_HIGH) then
                    int_w2_write <= '1';
                elsif (w_hs = '1') then
                    int_w2_write <= '0';
                end if;
            end if;
        end if;
    end process;

    process (ACLK)
    begin
        if (ACLK'event and ACLK = '1') then
            if (ARESET = '1') then
                int_w2_shift0 <= (others=>'0');
            elsif (ACLK_EN = '1') then
                if (w2_ce0 = '1') then
                    int_w2_shift0 <= w2_shift0;
                end if;
            end if;
        end if;
    end process;

    process (ACLK)
    begin
        if (ACLK'event and ACLK = '1') then
            if (ARESET = '1') then
                int_w3_read <= '0';
            elsif (ACLK_EN = '1') then
                if (ar_hs = '1' and raddr >= ADDR_W3_BASE and raddr <= ADDR_W3_HIGH) then
                    int_w3_read <= '1';
                else
                    int_w3_read <= '0';
                end if;
            end if;
        end if;
    end process;

    process (ACLK)
    begin
        if (ACLK'event and ACLK = '1') then
            if (ARESET = '1') then
                int_w3_write <= '0';
            elsif (ACLK_EN = '1') then
                if (aw_hs = '1' and UNSIGNED(AWADDR(ADDR_BITS-1 downto 0)) >= ADDR_W3_BASE and UNSIGNED(AWADDR(ADDR_BITS-1 downto 0)) <= ADDR_W3_HIGH) then
                    int_w3_write <= '1';
                elsif (w_hs = '1') then
                    int_w3_write <= '0';
                end if;
            end if;
        end if;
    end process;

    process (ACLK)
    begin
        if (ACLK'event and ACLK = '1') then
            if (ARESET = '1') then
                int_w3_shift0 <= (others=>'0');
            elsif (ACLK_EN = '1') then
                if (w3_ce0 = '1') then
                    int_w3_shift0 <= w3_shift0;
                end if;
            end if;
        end if;
    end process;


end architecture behave;

library IEEE;
USE IEEE.std_logic_1164.all;
USE IEEE.numeric_std.all;

entity snn_top_control_s_axi_ram is
    generic (
        MEM_STYLE  : STRING :="auto";
        MEM_TYPE   : STRING :="S2P";
        BYTE_WIDTH : INTEGER :=8;
        WIDTH   : INTEGER :=32;
        DEPTH   : INTEGER :=256;
        BYTES   : INTEGER :=4;
        AWIDTH  : INTEGER :=8);
    port (
        clk0    : in  STD_LOGIC;
        address0: in  UNSIGNED(AWIDTH-1 downto 0);
        ce0     : in  STD_LOGIC;
        we0     : in  UNSIGNED(BYTES-1 downto 0);
        d0      : in  UNSIGNED(WIDTH-1 downto 0);
        q0      : out UNSIGNED(WIDTH-1 downto 0);
        clk1    : in  STD_LOGIC;
        address1: in  UNSIGNED(AWIDTH-1 downto 0);
        ce1     : in  STD_LOGIC;
        we1     : in  UNSIGNED(BYTES-1 downto 0);
        d1      : in  UNSIGNED(WIDTH-1 downto 0);
        q1      : out UNSIGNED(WIDTH-1 downto 0));

end entity snn_top_control_s_axi_ram;

architecture behave of snn_top_control_s_axi_ram is
    signal address0_tmp : UNSIGNED(AWIDTH-1 downto 0);
    signal address1_tmp : UNSIGNED(AWIDTH-1 downto 0);
    type RAM_T is array (0 to DEPTH - 1) of UNSIGNED(WIDTH - 1 downto 0);
    shared variable mem : RAM_T := (others => (others => '0'));
    attribute ram_style: string;
    attribute ram_style of mem: variable is MEM_STYLE;

    function port_type_gen( MEM_TYPE: STRING; MEM_STYLE: STRING; PORT_NAME: STRING) return STRING is
    begin
        if (MEM_TYPE = "S2P") and (PORT_NAME = "PORT0") then
            return "WO";
        elsif((MEM_TYPE = "S2P") and (PORT_NAME = "PORT1")) or ((MEM_TYPE = "2P") and (PORT_NAME = "PORT0")) then
            return "RO";
        elsif (MEM_STYLE = "hls_ultra") then
            return "RWNC";
        else
            return "RWRF";
        end if;
    end port_type_gen;
    constant PORT0 :STRING := port_type_gen(MEM_TYPE, MEM_STYLE, "PORT0");
    constant PORT1 :STRING := port_type_gen(MEM_TYPE, MEM_STYLE, "PORT1");

    function or_reduce( V: UNSIGNED) return std_logic is
    variable result: std_logic;
    begin
        for i in V'range loop
            if i = V'left then
                result := V(i);
            else
                result := result OR V(i);
            end if;
            exit when result = '1';
        end loop;
        return result;
    end or_reduce;

begin

    process (address0)
    begin
    address0_tmp <= address0;
    --synthesis translate_off
        if (address0 > DEPTH-1) then
            address0_tmp <= (others => '0');
        else
            address0_tmp <= address0;
        end if;
    --synthesis translate_on
    end process;

    process (address1)
    begin
    address1_tmp <= address1;
    --synthesis translate_off
        if (address1 > DEPTH-1) then
            address1_tmp <= (others => '0');
        else
            address1_tmp <= address1;
        end if;
    --synthesis translate_on
    end process;

    --read port 0
    read_p0_rf : if (PORT0 = "RO" or PORT0 = "RWRF") generate
        process (clk0) begin
            if (clk0'event and clk0 = '1') then
                if (ce0 = '1') then
                    q0 <= mem(to_integer(address0_tmp));
                end if;
            end if;
        end process;
    end generate read_p0_rf;

    read_p0_nc : if (PORT0 = "RWNC") generate
        process (clk0) begin
            if (clk0'event and clk0 = '1') then
                if (ce0 = '1') then
                    if (we0 = (we0'range => '0')) then
                        q0 <= mem(to_integer(address0_tmp));
                    end if;
                end if;
            end if;
        end process;
    end generate read_p0_nc;

    --read port 1
    read_p1_rf : if (PORT1 = "RO" or PORT1 = "RWRF") generate
        process (clk1) begin
            if (clk1'event and clk1 = '1') then
                if (ce1 = '1') then
                    q1 <= mem(to_integer(address1_tmp));
                end if;
            end if;
        end process;
    end generate read_p1_rf;

    read_p1_nc : if (PORT1 = "RWNC") generate
        process (clk1) begin
            if (clk1'event and clk1 = '1') then
                if (ce1 = '1') then
                    if (we1 = (we1'range => '0')) then
                        q1 <= mem(to_integer(address1_tmp));
                    end if;
                end if;
            end if;
        end process;
    end generate read_p1_nc;

    --write port 0
    write_p0 : if (PORT0 /= "RO") generate
        process (clk0)
        begin
            if (clk0'event and clk0 = '1') then
                if (ce0 = '1') then
                for i in 0 to BYTES - 1 loop
                    if (we0(i) = '1') then
                        mem(to_integer(address0_tmp))((i+1)*BYTE_WIDTH-1 downto i*BYTE_WIDTH) := d0((i+1)*BYTE_WIDTH-1 downto i*BYTE_WIDTH);
                    end if;
                end loop;
                end if;
            end if;
        end process;
    end generate write_p0;

    --write port 1
    write_p1 : if (PORT1 /= "RO") generate
        process (clk1)
        begin
            if (clk1'event and clk1 = '1') then
                if (ce1 = '1') then
                for i in 0 to BYTES - 1 loop
                    if (we1(i) = '1') then
                        mem(to_integer(address1_tmp))((i+1)*BYTE_WIDTH-1 downto i*BYTE_WIDTH) := d1((i+1)*BYTE_WIDTH-1 downto i*BYTE_WIDTH);
                    end if;
                end loop;
                end if;
            end if;
        end process;
    end generate write_p1;

end architecture behave;


