## Project Structure

```text
group2_driving_simulator/
│
├── Vitis/                             # Vitis workspace root directory
│   └── final/                         # Top-level application project
│       ├── final_core0/               # Application project for CPU core 0
│       │   └── src/                   # Source files for core 0
│       │       └── assets/            # Sprites
│       │
│       └── final_core1/               # Application project for CPU core 1
│           └── src/                   # Source files for core 0
│
├── dual_core/                         # Vivado hardware project
│   └── LabTest.srcs/                  # Main vivado source directory
|       └── constrs_1                  # Holds constraint files
|           └── imports                # Manually imported files
|       └── sources_1                  # Custom design modules
│   ├── led_controller_1.0/            # LED controller IP
│   └── zed_audio_ctrl/                # Audio controller for the Zedboard i2s audio codec
│
├── ip_repo/                           # Folder containing IPs created and modified
│   └── lfsr_ip_1.0/                   # LFSR RNG described in Section 5.2.1 of group report
|       ├── bd                         # Block design integration files
|       ├── drivers/lfsr_ip_v1_0       # Software driver for LFSR IP
|       ├── example_designs            # Test/demo designs
|       ├── hdl                        # Hardware implementation
|       └── xgui                       # Vivado IP GUI configuration files
|
│   └── obstacle_pos_1.0/              # Obstacle position generator IP described in 5.2.1 of group report
|       ├── bd                         # Block design integration files
|       ├── drivers/obstacle_pos_v1_0  # Software design for obstacle position generator
|       ├── example_designs            # test/demo designs
|       ├── hdl                        # hardware implementation
|       └── xgui                       # Vivado IP GUI configuration files
|
│   └── vga_controller_ip/             # Modified version of lab tutorial VGA controller
|       ├── vga_controller_ip.cache/wt # Cached intermediate data
|       ├──vga_controller_ip.hw        # Hardware handoff files 
|       ├──vga_controller_ip.ip_user_files   # generated support files
|       ├──vga_controlller_ip.runs/jobs  # build run data
|       └──vga_controller_ip.srcs/sources_1   # source files for IP
