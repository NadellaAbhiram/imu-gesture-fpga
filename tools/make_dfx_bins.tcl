# Turns the two partial bitstreams into .bin files.  Run from the repository root:
#   vivado -mode batch -source tools/make_dfx_bins.tcl
set root [file normalize [file dirname [info script]]/..]
set runs $root/vivado/dfx/project/CNN_SNN_IMU.runs
foreach {n run} {snn impl_1 cnn child_0_impl_1} {
    set bit [lindex [glob $runs/$run/*rp_${n}_inst_0_partial.bit] 0]
    write_cfgmem -force -format bin -interface SMAPx32 -disablebitswap -loadbit "up 0x0 $bit" $root/tools/$n.bin
}
