vlib work
vlib activehdl

vlib activehdl/xilinx_vip
vlib activehdl/xpm
vlib activehdl/axi_infrastructure_v1_1_0
vlib activehdl/axi_vip_v1_1_8
vlib activehdl/processing_system7_vip_v1_0_10
vlib activehdl/xil_defaultlib
vlib activehdl/generic_baseblocks_v2_1_0
vlib activehdl/axi_register_slice_v2_1_22
vlib activehdl/fifo_generator_v13_2_5
vlib activehdl/axi_data_fifo_v2_1_21
vlib activehdl/axi_crossbar_v2_1_23
vlib activehdl/lib_cdc_v1_0_2
vlib activehdl/proc_sys_reset_v5_0_13
vlib activehdl/axi_lite_ipif_v3_0_4
vlib activehdl/interrupt_control_v3_1_4
vlib activehdl/axi_gpio_v2_0_24
vlib activehdl/lib_pkg_v1_0_2
vlib activehdl/axi_timer_v2_0_24
vlib activehdl/xlconcat_v2_1_4
vlib activehdl/xlconstant_v1_1_7
vlib activehdl/util_vector_logic_v2_0_1
vlib activehdl/axi_clock_converter_v2_1_21
vlib activehdl/axi_protocol_converter_v2_1_22

vmap xilinx_vip activehdl/xilinx_vip
vmap xpm activehdl/xpm
vmap axi_infrastructure_v1_1_0 activehdl/axi_infrastructure_v1_1_0
vmap axi_vip_v1_1_8 activehdl/axi_vip_v1_1_8
vmap processing_system7_vip_v1_0_10 activehdl/processing_system7_vip_v1_0_10
vmap xil_defaultlib activehdl/xil_defaultlib
vmap generic_baseblocks_v2_1_0 activehdl/generic_baseblocks_v2_1_0
vmap axi_register_slice_v2_1_22 activehdl/axi_register_slice_v2_1_22
vmap fifo_generator_v13_2_5 activehdl/fifo_generator_v13_2_5
vmap axi_data_fifo_v2_1_21 activehdl/axi_data_fifo_v2_1_21
vmap axi_crossbar_v2_1_23 activehdl/axi_crossbar_v2_1_23
vmap lib_cdc_v1_0_2 activehdl/lib_cdc_v1_0_2
vmap proc_sys_reset_v5_0_13 activehdl/proc_sys_reset_v5_0_13
vmap axi_lite_ipif_v3_0_4 activehdl/axi_lite_ipif_v3_0_4
vmap interrupt_control_v3_1_4 activehdl/interrupt_control_v3_1_4
vmap axi_gpio_v2_0_24 activehdl/axi_gpio_v2_0_24
vmap lib_pkg_v1_0_2 activehdl/lib_pkg_v1_0_2
vmap axi_timer_v2_0_24 activehdl/axi_timer_v2_0_24
vmap xlconcat_v2_1_4 activehdl/xlconcat_v2_1_4
vmap xlconstant_v1_1_7 activehdl/xlconstant_v1_1_7
vmap util_vector_logic_v2_0_1 activehdl/util_vector_logic_v2_0_1
vmap axi_clock_converter_v2_1_21 activehdl/axi_clock_converter_v2_1_21
vmap axi_protocol_converter_v2_1_22 activehdl/axi_protocol_converter_v2_1_22

vlog -work xilinx_vip  -sv2k12 "+incdir+E:/Xilinx/Vivado/2020.2/data/xilinx_vip/include" \
"E:/Xilinx/Vivado/2020.2/data/xilinx_vip/hdl/axi4stream_vip_axi4streampc.sv" \
"E:/Xilinx/Vivado/2020.2/data/xilinx_vip/hdl/axi_vip_axi4pc.sv" \
"E:/Xilinx/Vivado/2020.2/data/xilinx_vip/hdl/xil_common_vip_pkg.sv" \
"E:/Xilinx/Vivado/2020.2/data/xilinx_vip/hdl/axi4stream_vip_pkg.sv" \
"E:/Xilinx/Vivado/2020.2/data/xilinx_vip/hdl/axi_vip_pkg.sv" \
"E:/Xilinx/Vivado/2020.2/data/xilinx_vip/hdl/axi4stream_vip_if.sv" \
"E:/Xilinx/Vivado/2020.2/data/xilinx_vip/hdl/axi_vip_if.sv" \
"E:/Xilinx/Vivado/2020.2/data/xilinx_vip/hdl/clk_vip_if.sv" \
"E:/Xilinx/Vivado/2020.2/data/xilinx_vip/hdl/rst_vip_if.sv" \

vlog -work xpm  -sv2k12 "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/ec67/hdl" "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/34f8/hdl" "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/d0f7" "+incdir+E:/Xilinx/Vivado/2020.2/data/xilinx_vip/include" \
"E:/Xilinx/Vivado/2020.2/data/ip/xpm/xpm_cdc/hdl/xpm_cdc.sv" \
"E:/Xilinx/Vivado/2020.2/data/ip/xpm/xpm_memory/hdl/xpm_memory.sv" \

vcom -work xpm -93 \
"E:/Xilinx/Vivado/2020.2/data/ip/xpm/xpm_VCOMP.vhd" \

vlog -work axi_infrastructure_v1_1_0  -v2k5 "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/ec67/hdl" "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/34f8/hdl" "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/d0f7" "+incdir+E:/Xilinx/Vivado/2020.2/data/xilinx_vip/include" \
"../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/ec67/hdl/axi_infrastructure_v1_1_vl_rfs.v" \

vlog -work axi_vip_v1_1_8  -sv2k12 "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/ec67/hdl" "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/34f8/hdl" "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/d0f7" "+incdir+E:/Xilinx/Vivado/2020.2/data/xilinx_vip/include" \
"../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/94c3/hdl/axi_vip_v1_1_vl_rfs.sv" \

vlog -work processing_system7_vip_v1_0_10  -sv2k12 "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/ec67/hdl" "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/34f8/hdl" "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/d0f7" "+incdir+E:/Xilinx/Vivado/2020.2/data/xilinx_vip/include" \
"../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/34f8/hdl/processing_system7_vip_v1_0_vl_rfs.sv" \

vlog -work xil_defaultlib  -v2k5 "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/ec67/hdl" "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/34f8/hdl" "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/d0f7" "+incdir+E:/Xilinx/Vivado/2020.2/data/xilinx_vip/include" \
"../../../bd/LabTest/ip/LabTest_processing_system7_0_0/sim/LabTest_processing_system7_0_0.v" \

vlog -work generic_baseblocks_v2_1_0  -v2k5 "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/ec67/hdl" "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/34f8/hdl" "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/d0f7" "+incdir+E:/Xilinx/Vivado/2020.2/data/xilinx_vip/include" \
"../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/b752/hdl/generic_baseblocks_v2_1_vl_rfs.v" \

vlog -work axi_register_slice_v2_1_22  -v2k5 "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/ec67/hdl" "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/34f8/hdl" "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/d0f7" "+incdir+E:/Xilinx/Vivado/2020.2/data/xilinx_vip/include" \
"../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/af2c/hdl/axi_register_slice_v2_1_vl_rfs.v" \

vlog -work fifo_generator_v13_2_5  -v2k5 "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/ec67/hdl" "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/34f8/hdl" "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/d0f7" "+incdir+E:/Xilinx/Vivado/2020.2/data/xilinx_vip/include" \
"../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/276e/simulation/fifo_generator_vlog_beh.v" \

vcom -work fifo_generator_v13_2_5 -93 \
"../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/276e/hdl/fifo_generator_v13_2_rfs.vhd" \

vlog -work fifo_generator_v13_2_5  -v2k5 "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/ec67/hdl" "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/34f8/hdl" "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/d0f7" "+incdir+E:/Xilinx/Vivado/2020.2/data/xilinx_vip/include" \
"../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/276e/hdl/fifo_generator_v13_2_rfs.v" \

vlog -work axi_data_fifo_v2_1_21  -v2k5 "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/ec67/hdl" "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/34f8/hdl" "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/d0f7" "+incdir+E:/Xilinx/Vivado/2020.2/data/xilinx_vip/include" \
"../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/54c0/hdl/axi_data_fifo_v2_1_vl_rfs.v" \

vlog -work axi_crossbar_v2_1_23  -v2k5 "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/ec67/hdl" "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/34f8/hdl" "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/d0f7" "+incdir+E:/Xilinx/Vivado/2020.2/data/xilinx_vip/include" \
"../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/bc0a/hdl/axi_crossbar_v2_1_vl_rfs.v" \

vlog -work xil_defaultlib  -v2k5 "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/ec67/hdl" "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/34f8/hdl" "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/d0f7" "+incdir+E:/Xilinx/Vivado/2020.2/data/xilinx_vip/include" \
"../../../bd/LabTest/ip/LabTest_xbar_0/sim/LabTest_xbar_0.v" \

vcom -work lib_cdc_v1_0_2 -93 \
"../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/ef1e/hdl/lib_cdc_v1_0_rfs.vhd" \

vcom -work proc_sys_reset_v5_0_13 -93 \
"../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/8842/hdl/proc_sys_reset_v5_0_vh_rfs.vhd" \

vcom -work xil_defaultlib -93 \
"../../../bd/LabTest/ip/LabTest_rst_ps7_0_100M_0/sim/LabTest_rst_ps7_0_100M_0.vhd" \

vcom -work axi_lite_ipif_v3_0_4 -93 \
"../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/66ea/hdl/axi_lite_ipif_v3_0_vh_rfs.vhd" \

vcom -work interrupt_control_v3_1_4 -93 \
"../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/a040/hdl/interrupt_control_v3_1_vh_rfs.vhd" \

vcom -work axi_gpio_v2_0_24 -93 \
"../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/4318/hdl/axi_gpio_v2_0_vh_rfs.vhd" \

vcom -work xil_defaultlib -93 \
"../../../bd/LabTest/ip/LabTest_axi_gpio_0_0/sim/LabTest_axi_gpio_0_0.vhd" \
"../../../bd/LabTest/ip/LabTest_axi_gpio_1_0/sim/LabTest_axi_gpio_1_0.vhd" \
"../../../bd/LabTest/ipshared/8faf/zed_audio_ctrl.srcs/sources_1/imports/i2s_audio/family_support.vhd" \
"../../../bd/LabTest/ipshared/8faf/zed_audio_ctrl.srcs/sources_1/imports/i2s_audio/common_types.vhd" \
"../../../bd/LabTest/ipshared/8faf/zed_audio_ctrl.srcs/sources_1/imports/i2s_audio/pselect_f.vhd" \
"../../../bd/LabTest/ipshared/8faf/zed_audio_ctrl.srcs/sources_1/imports/i2s_audio/address_decoder.vhd" \
"../../../bd/LabTest/ipshared/8faf/zed_audio_ctrl.srcs/sources_1/imports/i2s_audio/slave_attachment.vhd" \
"../../../bd/LabTest/ipshared/8faf/zed_audio_ctrl.srcs/sources_1/imports/i2s_audio/axi_lite_ipif.vhd" \
"../../../bd/LabTest/ipshared/8faf/zed_audio_ctrl.srcs/sources_1/imports/i2s_audio/user_logic.vhd" \
"../../../bd/LabTest/ipshared/8faf/zed_audio_ctrl.srcs/sources_1/imports/i2s_audio/iis_deser.vhd" \
"../../../bd/LabTest/ipshared/8faf/zed_audio_ctrl.srcs/sources_1/imports/i2s_audio/iis_ser.vhd" \
"../../../bd/LabTest/ipshared/8faf/zed_audio_ctrl.srcs/sources_1/imports/i2s_audio/i2s_ctrl.vhd" \
"../../../bd/LabTest/ip/LabTest_zed_audio_ctrl_0_5/sim/LabTest_zed_audio_ctrl_0_5.vhd" \

vlog -work xil_defaultlib  -v2k5 "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/ec67/hdl" "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/34f8/hdl" "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/d0f7" "+incdir+E:/Xilinx/Vivado/2020.2/data/xilinx_vip/include" \
"../../../bd/LabTest/ip/LabTest_clk_wiz_0_0/LabTest_clk_wiz_0_0_clk_wiz.v" \
"../../../bd/LabTest/ip/LabTest_clk_wiz_0_0/LabTest_clk_wiz_0_0.v" \

vcom -work lib_pkg_v1_0_2 -93 \
"../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/0513/hdl/lib_pkg_v1_0_rfs.vhd" \

vcom -work axi_timer_v2_0_24 -93 \
"../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/70d6/hdl/axi_timer_v2_0_vh_rfs.vhd" \

vcom -work xil_defaultlib -93 \
"../../../bd/LabTest/ip/LabTest_axi_timer_0_0/sim/LabTest_axi_timer_0_0.vhd" \
"../../../bd/LabTest/ip/LabTest_proc_sys_reset_0_0/sim/LabTest_proc_sys_reset_0_0.vhd" \

vlog -work xlconcat_v2_1_4  -v2k5 "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/ec67/hdl" "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/34f8/hdl" "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/d0f7" "+incdir+E:/Xilinx/Vivado/2020.2/data/xilinx_vip/include" \
"../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/4b67/hdl/xlconcat_v2_1_vl_rfs.v" \

vlog -work xil_defaultlib  -v2k5 "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/ec67/hdl" "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/34f8/hdl" "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/d0f7" "+incdir+E:/Xilinx/Vivado/2020.2/data/xilinx_vip/include" \
"../../../bd/LabTest/ip/LabTest_xlconcat_0_0/sim/LabTest_xlconcat_0_0.v" \

vcom -work xil_defaultlib -93 \
"../../../bd/LabTest/ip/LabTest_rst_ps7_0_125M_0/sim/LabTest_rst_ps7_0_125M_0.vhd" \
"../../../bd/LabTest/ip/LabTest_axi_gpio_2_0/sim/LabTest_axi_gpio_2_0.vhd" \

vlog -work xil_defaultlib  -v2k5 "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/ec67/hdl" "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/34f8/hdl" "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/d0f7" "+incdir+E:/Xilinx/Vivado/2020.2/data/xilinx_vip/include" \
"../../../bd/LabTest/ip/fifo_generator_0/sim/fifo_generator_0.v" \

vcom -work xil_defaultlib -93 \
"../../../bd/LabTest/ipshared/707c/vga_controller.vhd" \
"../../../bd/LabTest/ip/LabTest_vga_controller_0_0_2/sim/LabTest_vga_controller_0_0.vhd" \

vlog -work xil_defaultlib  -v2k5 "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/ec67/hdl" "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/34f8/hdl" "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/d0f7" "+incdir+E:/Xilinx/Vivado/2020.2/data/xilinx_vip/include" \
"../../../bd/LabTest/ipshared/5f46/hdl/obstacle_pos_v1_0_S00_AXI.v" \
"../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/5f46/hdl/obstacle_seed_core.v" \
"../../../bd/LabTest/ipshared/5f46/hdl/obstacle_pos_v1_0.v" \
"../../../bd/LabTest/ip/LabTest_obstacle_pos_0_0/sim/LabTest_obstacle_pos_0_0.v" \

vlog -work xlconstant_v1_1_7  -v2k5 "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/ec67/hdl" "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/34f8/hdl" "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/d0f7" "+incdir+E:/Xilinx/Vivado/2020.2/data/xilinx_vip/include" \
"../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/fcfc/hdl/xlconstant_v1_1_vl_rfs.v" \

vlog -work xil_defaultlib  -v2k5 "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/ec67/hdl" "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/34f8/hdl" "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/d0f7" "+incdir+E:/Xilinx/Vivado/2020.2/data/xilinx_vip/include" \
"../../../bd/LabTest/ip/LabTest_xlconstant_0_0/sim/LabTest_xlconstant_0_0.v" \
"../../../bd/LabTest/ipshared/5092/hdl/lfsr_ip_v1_0_S00_AXI.v" \
"../../../bd/LabTest/ipshared/5092/hdl/lfsr_ip_v1_0.v" \
"../../../bd/LabTest/ip/LabTest_lfsr_ip_0_0/sim/LabTest_lfsr_ip_0_0.v" \
"../../../bd/LabTest/ip/LabTest_obstacle_render_0_0/sim/LabTest_obstacle_render_0_0.v" \
"../../../bd/LabTest/ip/LabTest_text_render_wrapper_0_0/sim/LabTest_text_render_wrapper_0_0.v" \

vlog -work util_vector_logic_v2_0_1  -v2k5 "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/ec67/hdl" "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/34f8/hdl" "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/d0f7" "+incdir+E:/Xilinx/Vivado/2020.2/data/xilinx_vip/include" \
"../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/3f90/hdl/util_vector_logic_v2_0_vl_rfs.v" \

vlog -work xil_defaultlib  -v2k5 "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/ec67/hdl" "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/34f8/hdl" "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/d0f7" "+incdir+E:/Xilinx/Vivado/2020.2/data/xilinx_vip/include" \
"../../../bd/LabTest/ip/LabTest_util_vector_logic_0_0/sim/LabTest_util_vector_logic_0_0.v" \

vcom -work xil_defaultlib -93 \
"../../../bd/LabTest/ip/LabTest_axi_gpio_3_0/sim/LabTest_axi_gpio_3_0.vhd" \

vlog -work axi_clock_converter_v2_1_21  -v2k5 "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/ec67/hdl" "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/34f8/hdl" "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/d0f7" "+incdir+E:/Xilinx/Vivado/2020.2/data/xilinx_vip/include" \
"../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/1304/hdl/axi_clock_converter_v2_1_vl_rfs.v" \

vlog -work xil_defaultlib  -v2k5 "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/ec67/hdl" "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/34f8/hdl" "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/d0f7" "+incdir+E:/Xilinx/Vivado/2020.2/data/xilinx_vip/include" \
"../../../bd/LabTest/ip/LabTest_auto_cc_1/sim/LabTest_auto_cc_1.v" \

vlog -work axi_protocol_converter_v2_1_22  -v2k5 "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/ec67/hdl" "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/34f8/hdl" "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/d0f7" "+incdir+E:/Xilinx/Vivado/2020.2/data/xilinx_vip/include" \
"../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/5cee/hdl/axi_protocol_converter_v2_1_vl_rfs.v" \

vlog -work xil_defaultlib  -v2k5 "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/ec67/hdl" "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/34f8/hdl" "+incdir+../../../../LabTest.gen/sources_1/bd/LabTest/ipshared/d0f7" "+incdir+E:/Xilinx/Vivado/2020.2/data/xilinx_vip/include" \
"../../../bd/LabTest/ip/LabTest_auto_pc_0/sim/LabTest_auto_pc_0.v" \
"../../../bd/LabTest/ip/LabTest_auto_cc_0/sim/LabTest_auto_cc_0.v" \
"../../../bd/LabTest/sim/LabTest.v" \

vlog -work xil_defaultlib \
"glbl.v"

