# 2 MHz SPI clock made by clk_divider (100 MHz / 50)
create_generated_clock -name clk_spi -source [get_pins IMU_UART_i/clk_divider_0/U0/clk_div_sig_reg/C] -divide_by 50 [get_pins IMU_UART_i/clk_divider_0/U0/clk_div_sig_reg/Q]

# slow or hand-operated pins: no timing needed
set_false_path -from [get_ports {btn[*] MISO}]
set_false_path -to [get_ports {led_out[*] MOSI SCLK cs}]