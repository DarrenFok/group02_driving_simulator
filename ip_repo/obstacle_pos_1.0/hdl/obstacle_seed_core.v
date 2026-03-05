`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: Darren Fok
// 
// Create Date: 03/03/2026 09:17:36 PM
// Design Name: 
// Module Name: obstacle_seed_core
// Project Name: 
// Target Devices: 
// Tool Versions: 
// Description: Logic that receives LFSR seed input, and generates position, width, height of obstacle
// 
// Dependencies: 
// 
// Revision:
// Revision 0.01 - File Created
// Additional Comments:
// 
//////////////////////////////////////////////////////////////////////////////////

// TODO: Specify more bounds to restrict where things can be spawned 

module obstacle_seed_core #(
    parameter integer SCREEN_W = 1280, // screen sizes
    parameter integer SCREEN_H = 1024,
    parameter integer MIN_SIZE = 16 // to ensure obstacle isn't too small
    )(
    input wire[7:0] seed,
    output wire[15:0] x,
    output wire[15:0] y,
    output wire[15:0] w,
    output wire[15:0] h
    );
    
    // pass data from seeds
    wire[6:0] sx = seed[6:0];
    wire[6:0] sy = {seed[3:0], seed[7:5]};
    
    wire[3:0] sw = seed[3:0];
    wire[3:0] sh = seed[7:4];
    
    // generate width and height
    wire[15:0] w_raw = MIN_SIZE + {sw, 3'b000}; // range of 16-136
    wire[15:0] h_raw = MIN_SIZE + {sh, 3'b000};
    
    // generate x/y positions
    wire[15:0] x_raw = {sx, 3'b000};
    wire[15:0] y_raw = {sy, 3'b000};
    
    // clamp, so obstacle stays on screen
    wire[15:0] x_max = (SCREEN_W - 1) - w_raw;
    wire[15:0] y_max = (SCREEN_H - 1) - h_raw;
    
    // assign values for output
    assign w = w_raw;
    assign h = h_raw;
    assign x = (x_raw > x_max) ? x_max : x_raw;
    assign y = (y_raw > y_max) ? y_max : y_raw;
     
endmodule
