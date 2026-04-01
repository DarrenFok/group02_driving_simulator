`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 03/14/2026 10:28:45 PM
// Design Name: 
// Module Name: blink_gen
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

module blink_gen #(
    parameter integer CLK_FREQ_HZ = 100_000_000, // hardware clock frequency
    parameter integer BLINK_HZ = 2 // blink cycle
)(
    input wire clk,
    input wire rst,
    output reg  blink
);

    localparam integer COUNT_MAX = CLK_FREQ_HZ / (2 * BLINK_HZ);

    reg [31:0] count;

    always @(posedge clk) begin
        if (rst) begin
            count <= 32'd0;
            blink <= 1'b0;
        end
        else begin
            if (count == COUNT_MAX - 1) begin
                count <= 32'd0;
                blink <= ~blink;
            end
            else begin
                count <= count + 1;
            end
        end
    end

endmodule
