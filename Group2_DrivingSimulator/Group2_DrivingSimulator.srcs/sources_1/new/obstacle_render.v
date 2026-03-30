`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: Darren Fok
// 
// Create Date: 03/14/2026 10:58:17 AM
// Design Name: 
// Module Name: obstacle_render
// Project Name: 
// Target Devices: 
// Tool Versions: 
// Description: Takes coordinates from obstacle_pos block to live render the correct color of the obstacle
//              in the correct positions
// 
// Dependencies: 
// 
// Revision:
// Revision 0.01 - File Created
// Additional Comments:
// 
//////////////////////////////////////////////////////////////////////////////////


module obstacle_render #(
    parameter integer PIX_W = 12 // how wide pixel coordinates are
    )(
    // from VGA controller
    input wire[PIX_W-1:0] pix_x,
    input wire[PIX_W-1:0] pix_y,
    input wire video_on,
    
    // from obstacle position generator
    input wire[15:0] obs_x,
    input wire[15:0] obs_y,
    input wire[15:0] obs_w,
    input wire[15:0] obs_h,
    input wire obstacle_enable,
    
    output reg obstacle_on, // whether obstacle should be drawn 
    output reg[11:0] obstacle_rgb // color of obstacle pixel
    );
    
    // internal wires
    wire inside_x; // is x-coordinate within obstacle x range
    wire inside_y; // is y-coordinate within obstacle y range
    wire inside_rect; // whether both x and y are within range
    wire above_bottom_border;
    
    // range check
    assign inside_x = ({4'd0, pix_x} >= obs_x) && ({4'd0, pix_x} < (obs_x + obs_w));
    assign inside_y = ({4'd0, pix_y} >= obs_y) && ({4'd0, pix_y} < (obs_y + obs_h));
    assign above_bottom_border = ({4'd0, pix_y} <= 16'd933);
    assign inside_rect = inside_x && inside_y && above_bottom_border;
    
    always @(*) begin
        if(video_on && obstacle_enable && inside_rect) begin
            obstacle_on = 1'b1;
            obstacle_rgb = 12'hF00; // red pixel
        end
        
        else begin
            obstacle_on = 1'b0;
            obstacle_rgb = 12'h000; // no obstacle pixel here, show framebuffer pixel instead
        end
    end
endmodule
