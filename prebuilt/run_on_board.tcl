# Loads one design (FPGA bitstream + program) onto a PYNQ-Z2 over USB.
# Run:  xsdb run_on_board.tcl cnn      (or snn, or dfx)
set here [file dirname [file normalize [info script]]]
set n [lindex $argv 0]
if {$n ni {cnn snn dfx}} { puts "usage: xsdb run_on_board.tcl cnn|snn|dfx"; exit 1 }
set dir [file join $here $n]
connect
targets -set -nocase -filter {name =~ "arm*#0"}
rst -system
after 1500
targets -set -nocase -filter {name =~ "xc7z*"}
fpga -file [file join $dir $n.bit]
targets -set -nocase -filter {name =~ "arm*#0"}
source [file join $dir ps7_init.tcl]
ps7_init
ps7_post_config
dow [file join $dir ${n}_live.elf]
con
after 1000
puts "LOADED $n"
