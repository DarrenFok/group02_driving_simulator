`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 03/14/2026 10:08:19 PM
// Design Name: 
// Module Name: font_rom
// Project Name: 
// Target Devices: 
// Tool Versions: 
// Description:  8x8 lookup table for uppercase letters needed by words in the application
// 
// Dependencies: 
// 
// Revision:
// Revision 0.01 - File Created
// Additional Comments:
// 
//////////////////////////////////////////////////////////////////////////////////

module font_rom(
    input  wire [7:0] ascii,
    input  wire [2:0] row,
    output reg  [7:0] bits
);

    always @(*) begin
        bits = 8'b00000000;

        case (ascii)

            " ": begin
                case (row)
                    3'd0: bits = 8'b00000000;
                    3'd1: bits = 8'b00000000;
                    3'd2: bits = 8'b00000000;
                    3'd3: bits = 8'b00000000;
                    3'd4: bits = 8'b00000000;
                    3'd5: bits = 8'b00000000;
                    3'd6: bits = 8'b00000000;
                    3'd7: bits = 8'b00000000;
                endcase
            end

            "A": begin
                case (row)
                    3'd0: bits = 8'b00011000;
                    3'd1: bits = 8'b00100100;
                    3'd2: bits = 8'b01000010;
                    3'd3: bits = 8'b01111110;
                    3'd4: bits = 8'b01000010;
                    3'd5: bits = 8'b01000010;
                    3'd6: bits = 8'b01000010;
                    3'd7: bits = 8'b00000000;
                endcase
            end

            "D": begin
                case (row)
                    3'd0: bits = 8'b01111000;
                    3'd1: bits = 8'b01000100;
                    3'd2: bits = 8'b01000010;
                    3'd3: bits = 8'b01000010;
                    3'd4: bits = 8'b01000010;
                    3'd5: bits = 8'b01000100;
                    3'd6: bits = 8'b01111000;
                    3'd7: bits = 8'b00000000;
                endcase
            end

            "E": begin
                case (row)
                    3'd0: bits = 8'b01111110;
                    3'd1: bits = 8'b01000000;
                    3'd2: bits = 8'b01000000;
                    3'd3: bits = 8'b01111100;
                    3'd4: bits = 8'b01000000;
                    3'd5: bits = 8'b01000000;
                    3'd6: bits = 8'b01111110;
                    3'd7: bits = 8'b00000000;
                endcase
            end

            "G": begin
                case (row)
                    3'd0: bits = 8'b00111100;
                    3'd1: bits = 8'b01000010;
                    3'd2: bits = 8'b01000000;
                    3'd3: bits = 8'b01001110;
                    3'd4: bits = 8'b01000010;
                    3'd5: bits = 8'b01000010;
                    3'd6: bits = 8'b00111100;
                    3'd7: bits = 8'b00000000;
                endcase
            end

            "I": begin
                case (row)
                    3'd0: bits = 8'b00111100;
                    3'd1: bits = 8'b00011000;
                    3'd2: bits = 8'b00011000;
                    3'd3: bits = 8'b00011000;
                    3'd4: bits = 8'b00011000;
                    3'd5: bits = 8'b00011000;
                    3'd6: bits = 8'b00111100;
                    3'd7: bits = 8'b00000000;
                endcase
            end

            "L": begin
                case (row)
                    3'd0: bits = 8'b01000000;
                    3'd1: bits = 8'b01000000;
                    3'd2: bits = 8'b01000000;
                    3'd3: bits = 8'b01000000;
                    3'd4: bits = 8'b01000000;
                    3'd5: bits = 8'b01000000;
                    3'd6: bits = 8'b01111110;
                    3'd7: bits = 8'b00000000;
                endcase
            end

            "M": begin
                case (row)
                    3'd0: bits = 8'b01000010;
                    3'd1: bits = 8'b01100110;
                    3'd2: bits = 8'b01011010;
                    3'd3: bits = 8'b01000010;
                    3'd4: bits = 8'b01000010;
                    3'd5: bits = 8'b01000010;
                    3'd6: bits = 8'b01000010;
                    3'd7: bits = 8'b00000000;
                endcase
            end

            "N": begin
                case (row)
                    3'd0: bits = 8'b01000010;
                    3'd1: bits = 8'b01100010;
                    3'd2: bits = 8'b01010010;
                    3'd3: bits = 8'b01001010;
                    3'd4: bits = 8'b01000110;
                    3'd5: bits = 8'b01000010;
                    3'd6: bits = 8'b01000010;
                    3'd7: bits = 8'b00000000;
                endcase
            end

            "O": begin
                case (row)
                    3'd0: bits = 8'b00111100;
                    3'd1: bits = 8'b01000010;
                    3'd2: bits = 8'b01000010;
                    3'd3: bits = 8'b01000010;
                    3'd4: bits = 8'b01000010;
                    3'd5: bits = 8'b01000010;
                    3'd6: bits = 8'b00111100;
                    3'd7: bits = 8'b00000000;
                endcase
            end

            "P": begin
                case (row)
                    3'd0: bits = 8'b01111100;
                    3'd1: bits = 8'b01000010;
                    3'd2: bits = 8'b01000010;
                    3'd3: bits = 8'b01111100;
                    3'd4: bits = 8'b01000000;
                    3'd5: bits = 8'b01000000;
                    3'd6: bits = 8'b01000000;
                    3'd7: bits = 8'b00000000;
                endcase
            end

            "Q": begin
                case (row)
                    3'd0: bits = 8'b00111100;
                    3'd1: bits = 8'b01000010;
                    3'd2: bits = 8'b01000010;
                    3'd3: bits = 8'b01000010;
                    3'd4: bits = 8'b01001010;
                    3'd5: bits = 8'b01000100;
                    3'd6: bits = 8'b00111010;
                    3'd7: bits = 8'b00000000;
                endcase
            end

            "R": begin
                case (row)
                    3'd0: bits = 8'b01111100;
                    3'd1: bits = 8'b01000010;
                    3'd2: bits = 8'b01000010;
                    3'd3: bits = 8'b01111100;
                    3'd4: bits = 8'b01001000;
                    3'd5: bits = 8'b01000100;
                    3'd6: bits = 8'b01000010;
                    3'd7: bits = 8'b00000000;
                endcase
            end

            "S": begin
                case (row)
                    3'd0: bits = 8'b00111100;
                    3'd1: bits = 8'b01000010;
                    3'd2: bits = 8'b01000000;
                    3'd3: bits = 8'b00111100;
                    3'd4: bits = 8'b00000010;
                    3'd5: bits = 8'b01000010;
                    3'd6: bits = 8'b00111100;
                    3'd7: bits = 8'b00000000;
                endcase
            end

            "T": begin
                case (row)
                    3'd0: bits = 8'b01111110;
                    3'd1: bits = 8'b00011000;
                    3'd2: bits = 8'b00011000;
                    3'd3: bits = 8'b00011000;
                    3'd4: bits = 8'b00011000;
                    3'd5: bits = 8'b00011000;
                    3'd6: bits = 8'b00011000;
                    3'd7: bits = 8'b00000000;
                endcase
            end

            "U": begin
                case (row)
                    3'd0: bits = 8'b01000010;
                    3'd1: bits = 8'b01000010;
                    3'd2: bits = 8'b01000010;
                    3'd3: bits = 8'b01000010;
                    3'd4: bits = 8'b01000010;
                    3'd5: bits = 8'b01000010;
                    3'd6: bits = 8'b00111100;
                    3'd7: bits = 8'b00000000;
                endcase
            end

            "V": begin
                case (row)
                    3'd0: bits = 8'b01000010;
                    3'd1: bits = 8'b01000010;
                    3'd2: bits = 8'b01000010;
                    3'd3: bits = 8'b01000010;
                    3'd4: bits = 8'b00100100;
                    3'd5: bits = 8'b00100100;
                    3'd6: bits = 8'b00011000;
                    3'd7: bits = 8'b00000000;
                endcase
            end

            "W": begin
                case (row)
                    3'd0: bits = 8'b01000010;
                    3'd1: bits = 8'b01000010;
                    3'd2: bits = 8'b01000010;
                    3'd3: bits = 8'b01011010;
                    3'd4: bits = 8'b01011010;
                    3'd5: bits = 8'b01100110;
                    3'd6: bits = 8'b01000010;
                    3'd7: bits = 8'b00000000;
                endcase
            end

            default: begin
                case (row)
                    3'd0: bits = 8'b00000000;
                    3'd1: bits = 8'b00000000;
                    3'd2: bits = 8'b00000000;
                    3'd3: bits = 8'b00000000;
                    3'd4: bits = 8'b00000000;
                    3'd5: bits = 8'b00000000;
                    3'd6: bits = 8'b00000000;
                    3'd7: bits = 8'b00000000;
                endcase
            end

        endcase
    end

endmodule
