`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 03/12/2026 01:24:12 AM
// Design Name: 
// Module Name: text_render_message_rom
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

module text_render_message_rom (
    input  wire [2:0] message_sel,
    input  wire [4:0] char_idx,

    output reg  [7:0] char_code,
    output reg  [4:0] msg_len
);

always @(*) begin

    //------------------------------------------------
    // message length lookup
    //------------------------------------------------
    case (message_sel)
        3'd0: msg_len = 5;   // START
        3'd1: msg_len = 5;   // PAUSE
        3'd2: msg_len = 6;   // RESUME
        3'd3: msg_len = 4;   // QUIT
        3'd4: msg_len = 17;  // DRIVING SIMULATOR
        3'd5: msg_len = 7;   // WARNING
        default: msg_len = 1;
    endcase


    //------------------------------------------------
    // character lookup
    //------------------------------------------------
    case (message_sel)

        //------------------------------------------------
        // START
        //------------------------------------------------
        3'd0: begin
            case (char_idx)
                5'd0: char_code = "S";
                5'd1: char_code = "T";
                5'd2: char_code = "A";
                5'd3: char_code = "R";
                5'd4: char_code = "T";
                default: char_code = " ";
            endcase
        end


        //------------------------------------------------
        // PAUSE
        //------------------------------------------------
        3'd1: begin
            case (char_idx)
                5'd0: char_code = "P";
                5'd1: char_code = "A";
                5'd2: char_code = "U";
                5'd3: char_code = "S";
                5'd4: char_code = "E";
                default: char_code = " ";
            endcase
        end


        //------------------------------------------------
        // RESUME
        //------------------------------------------------
        3'd2: begin
            case (char_idx)
                5'd0: char_code = "R";
                5'd1: char_code = "E";
                5'd2: char_code = "S";
                5'd3: char_code = "U";
                5'd4: char_code = "M";
                5'd5: char_code = "E";
                default: char_code = " ";
            endcase
        end


        //------------------------------------------------
        // QUIT
        //------------------------------------------------
        3'd3: begin
            case (char_idx)
                5'd0: char_code = "Q";
                5'd1: char_code = "U";
                5'd2: char_code = "I";
                5'd3: char_code = "T";
                default: char_code = " ";
            endcase
        end


        //------------------------------------------------
        // DRIVING SIMULATOR
        //------------------------------------------------
        3'd4: begin
            case (char_idx)
                5'd0:  char_code = "D";
                5'd1:  char_code = "R";
                5'd2:  char_code = "I";
                5'd3:  char_code = "V";
                5'd4:  char_code = "I";
                5'd5:  char_code = "N";
                5'd6:  char_code = "G";
                5'd7:  char_code = " ";
                5'd8:  char_code = "S";
                5'd9:  char_code = "I";
                5'd10: char_code = "M";
                5'd11: char_code = "U";
                5'd12: char_code = "L";
                5'd13: char_code = "A";
                5'd14: char_code = "T";
                5'd15: char_code = "O";
                5'd16: char_code = "R";
                default: char_code = " ";
            endcase
        end


        //------------------------------------------------
        // WARNING
        //------------------------------------------------
        3'd5: begin
            case (char_idx)
                5'd0: char_code = "W";
                5'd1: char_code = "A";
                5'd2: char_code = "R";
                5'd3: char_code = "N";
                5'd4: char_code = "I";
                5'd5: char_code = "N";
                5'd6: char_code = "G";
                default: char_code = " ";
            endcase
        end


        //------------------------------------------------
        // default
        //------------------------------------------------
        default: begin
            char_code = " ";
        end

    endcase
end

endmodule
