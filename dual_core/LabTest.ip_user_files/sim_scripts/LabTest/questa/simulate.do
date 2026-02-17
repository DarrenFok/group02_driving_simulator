onbreak {quit -f}
onerror {quit -f}

vsim -lib xil_defaultlib LabTest_opt

do {wave.do}

view wave
view structure
view signals

do {LabTest.udo}

run -all

quit -force
