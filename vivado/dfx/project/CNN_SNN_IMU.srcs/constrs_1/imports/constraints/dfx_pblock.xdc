create_pblock pblock_rp
add_cells_to_pblock [get_pblocks pblock_rp] [get_cells -quiet [list IMU_UART_i/rp_nn]]
resize_pblock [get_pblocks pblock_rp] -add {SLICE_X0Y0:SLICE_X103Y99 \
                                            DSP48_X0Y0:DSP48_X4Y39 \
                                            RAMB18_X0Y0:RAMB18_X4Y39 \
                                            RAMB36_X0Y0:RAMB36_X4Y19 \
}
set_property RESET_AFTER_RECONFIG true [get_pblocks pblock_rp]
set_property SNAPPING_MODE ON [get_pblocks pblock_rp]

