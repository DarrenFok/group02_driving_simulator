`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: Darren Fok
// 
// Create Date: 03/14/2026 09:53:49 PM
// Design Name: 
// Module Name: text_render
// Project Name: 
// Target Devices: 
// Tool Versions: 
// Description: 
// 
// Dependencies: 
// 
// Revision:
// Revision 0.01 - File Created
// Additional Comments:
// 
//////////////////////////////////////////////////////////////////////////////////

module text_render_wrapper(
    input wire clk,
    input wire rst,

    input wire[10:0] pix_x,
    input wire[10:0] pix_y,

    // scene/state control signals from software / top-level logic
    input wire[5:0] text_ctrl,
    
    output wire text_on,
    output wire[11:0] text_rgb,
    output wire show_obstacles
);
    // sub wires of text_ctrl for state control, scenes etc
    wire state_main_menu = text_ctrl[0];
    wire state_pause = text_ctrl[1];
    wire[1:0] menu_sel = text_ctrl[3:2];
    wire lane_violation_demo = text_ctrl[4];
    wire state_collision = text_ctrl[5];

    /**
    * Instantiate all sub-modules 
    **/
    
    // Warning blinker module
    wire blink;

    blink_gen #(
        .CLK_FREQ_HZ(100_000_000),
        .BLINK_HZ(2)
    ) u_blink_gen (
        .clk(clk),
        .rst(rst),
        .blink(blink)
    );

    // text layers
    wire title_on;
    wire start_on;
    wire quit_menu_on;
    wire pause_on;
    wire resume_on;
    wire quit_pause_on;
    wire warning_on;
    wire game_over_on;
    wire collisionquit_on;

    wire [11:0] title_rgb;
    wire [11:0] start_rgb;
    wire [11:0] quit_menu_rgb;
    wire [11:0] pause_rgb;
    wire [11:0] resume_rgb;
    wire [11:0] quit_pause_rgb;
    wire [11:0] warning_rgb;
    wire [11:0] game_over_rgb;
    wire [11:0] collisionquit_rgb;

    // main menu

    // title: "driving simulator"
    // title_x = px + (panel_w - 272) / 2;
    // title_y = py + 30;
    // With W=1280, H=1024:
    // panel_w=700, panel_h=500, px=290, py=262
    // => title_x = 504, title_y = 292
    text_render_core #(
        .TEXT_X(504),
        .TEXT_Y(292),
        .SCALE(2)
    ) u_title_text (
        .pix_x(pix_x),
        .pix_y(pix_y),
        .text_enable(state_main_menu),
        .blink_on(1'b1),
        .text_sel(3'd6),      // DRIVING SIMULATOR
        .text_color(12'hFFF), // white
        .text_on(title_on),
        .text_rgb(title_rgb)
    );

    // start button
    // start_x = bx + (box_w - 120) / 2;
    // start_y = by0 + (box_h - 24) / 2;
    // => bx=380, by0=388
    // => start_x=580, start_y=446
    text_render_core #(
        .TEXT_X(580),
        .TEXT_Y(446),
        .SCALE(3)
    ) u_start_text (
        .pix_x(pix_x),
        .pix_y(pix_y),
        .text_enable(state_main_menu),
        .blink_on(1'b1),
        .text_sel(3'd1),                               // START
        .text_color(12'hFFF),    // white otherwise
        .text_on(start_on),
        .text_rgb(start_rgb)
    );

    // quit button (main menu)
    // quit_x = bx + (box_w - 96) / 2;
    // quit_y = by1 + (box_h - 24) / 2;
    // by1 = by0 + 190 = 578
    // => quit_x=592, quit_y=636
    text_render_core #(
        .TEXT_X(592),
        .TEXT_Y(636),
        .SCALE(3)
    ) u_quit_menu_text (
        .pix_x(pix_x),
        .pix_y(pix_y),
        .text_enable(state_main_menu),
        .blink_on(1'b1),
        .text_sel(3'd2),                               // QUIT
        .text_color(12'hFFF),    // white otherwise
        .text_on(quit_menu_on),
        .text_rgb(quit_menu_rgb)
    );

    /**
    * Pause menu, contains "pause" title, continue and quit buttons
    **/

    // pause title
    // pause_x = px + (pw - 120) / 2;
    // pause_y = py + 40;
    // pw=720, ph=520, px=280, py=252
    // => pause_x=580, pause_y=292
    text_render_core #(
        .TEXT_X(580),
        .TEXT_Y(292),
        .SCALE(3)
    ) u_pause_text (
        .pix_x(pix_x),
        .pix_y(pix_y),
        .text_enable(state_pause),
        .blink_on(1'b1),
        .text_sel(3'd4),      // PAUSE
        .text_color(12'hFFF), // white
        .text_on(pause_on),
        .text_rgb(pause_rgb)
    );

    // resume button
    // resume_x = bx + (box_w - 144) / 2;
    // resume_y = by0 + (box_h - 24) / 2;
    // bx=380, by0=372
    // => resume_x=568, resume_y=430
    text_render_core #(
        .TEXT_X(568),
        .TEXT_Y(430),
        .SCALE(3)
    ) u_resume_text (
        .pix_x(pix_x),
        .pix_y(pix_y),
        .text_enable(state_pause),
        .blink_on(1'b1),
        .text_sel(3'd5),                               // RESUME
        .text_color(12'hFFF),    // white otherwise
        .text_on(resume_on),
        .text_rgb(resume_rgb)
    );

    // quit button (pause menu)
    // quit_x = bx + (box_w - 96) / 2;
    // quit_y = by1 + (box_h - 24) / 2;
    // by1 = by0 + 200 = 572
    // => quit_x=592, quit_y=630
    text_render_core #(
        .TEXT_X(592),
        .TEXT_Y(630),
        .SCALE(3)
    ) u_quit_pause_text (
        .pix_x(pix_x),
        .pix_y(pix_y),
        .text_enable(state_pause),
        .blink_on(1'b1),
        .text_sel(3'd2), // quit text
        .text_color(12'hFFF), // white
        .text_on(quit_pause_on),
        .text_rgb(quit_pause_rgb)
    );


    // HUD warning text (for when a lane violation occurs)
    // warning_x = (W - 168) / 2 = 556
    // warning_y = (90 - 24) / 2 = 33
    // scale = 3: how large the text should be, if 8x8, then need to size it up larger
    text_render_core #(
        .TEXT_X(556),
        .TEXT_Y(33),
        .SCALE(3)
    ) u_warning_text (
        .pix_x(pix_x),
        .pix_y(pix_y),
        .text_enable(lane_violation_demo),
        .blink_on(blink),
        .text_sel(3'd3), // WARNING
        .text_color(12'hFF0), // yellow
        .text_on(warning_on),
        .text_rgb(warning_rgb)
    );
    
    // game over text for when a collision occurs
    text_render_core #(
        .TEXT_X(532),   // centered roughly
        .TEXT_Y(390),   // top of your panel
        .SCALE(3)
    ) u_game_over_text (
        .pix_x(pix_x),
        .pix_y(pix_y),
        .text_enable(state_collision),
        .blink_on(1'b1),
        .text_sel(3'd7),
        .text_color(12'hF00), // red
        .text_on(game_over_on),
        .text_rgb(game_over_rgb)
    );
    
    // collision quit text for the game over menu that appears when collision occurs
    text_render_core #(
        .TEXT_X(592),   // centered inside your button
        .TEXT_Y(570),
        .SCALE(3)
    ) u_collisionquit_text (
        .pix_x(pix_x),
        .pix_y(pix_y),
        .text_enable(state_collision),
        .blink_on(1'b1),
        .text_sel(3'd2),
        .text_color(12'hFFF), // white
        .text_on(collisionquit_on),
        .text_rgb(collisionquit_rgb)
    );

    // Priority mux, with highest priorities going first
    assign text_on =
        game_over_on  |
        collisionquit_on   |
        warning_on    |
        pause_on      |
        resume_on     |
        quit_pause_on |
        title_on      |
        start_on      |
        quit_menu_on;

    assign text_rgb =
        game_over_on  ? game_over_rgb  :
        collisionquit_on   ? collisionquit_rgb   :
        warning_on    ? warning_rgb    :
        pause_on      ? pause_rgb      :
        resume_on     ? resume_rgb     :
        quit_pause_on ? quit_pause_rgb :
        title_on      ? title_rgb      :
        start_on      ? start_rgb      :
        quit_menu_on  ? quit_menu_rgb  :
                        12'h000;
                        
    assign show_obstacles = ~state_main_menu & ~state_pause & ~state_collision; // hide obstacles when on main menu and paused

    // debugging statements
//    assign text_on  = 1'b1;
//    assign text_rgb = 12'hFF0;   // bright yellow

endmodule
