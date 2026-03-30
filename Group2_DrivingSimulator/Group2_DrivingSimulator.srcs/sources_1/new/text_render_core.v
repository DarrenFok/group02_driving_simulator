`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 03/14/2026 10:11:01 PM
// Design Name: 
// Module Name: text_render_core
// Project Name: 
// Target Devices: 
// Tool Versions: 
// Description: Hardware text renderer for VGA pipeline, uses pixel coords and font ROM to render characters
// 
// Dependencies: 
// 
// Revision:
// Revision 0.01 - File Created
// Additional Comments:
// 
//////////////////////////////////////////////////////////////////////////////////


module text_render_core #(
    // top left corner of the text "box"
    parameter integer TEXT_X = 100,
    parameter integer TEXT_Y = 100,
    parameter integer SCALE = 2 // how large the text is
    )(
    input wire[10:0] pix_x,
    input wire[10:0] pix_y,
    
    input wire text_enable,
    input wire blink_on,
    input wire[2:0] text_sel, // chooses which word to render
    input wire[11:0] text_color, // color of text in VGA RGB format
    
    output wire text_on, // states whether pixel belongs to text
    output wire [11:0] text_rgb // color of the text pixel
    );
    
    // identifiers for switch
    localparam[2:0] TXT_NONE = 3'd0;
    localparam[2:0] TXT_START = 3'd1;
    localparam[2:0] TXT_QUIT = 3'd2;
    localparam[2:0] TXT_WARNING = 3'd3;
    localparam[2:0] TXT_PAUSE = 3'd4;
    localparam[2:0] TXT_RESUME = 3'd5;
    localparam[2:0] TXT_TITLE = 3'd6;
    localparam[2:0] TXT_GAMEOVER = 3'd7;
    
    reg[4:0] msg_len; // how long is the message?
    reg[7:0] ascii_char; // which ascii char from lookup table
    
    wire[4:0] char_index; // which character in the word
    // coords of pixel inside character
    wire[2:0] glyph_x;
    wire[2:0] glyph_y;
    
    wire [7:0] glyph_row_bits;
    wire font_bit;

    wire[10:0] rel_x;
    wire[10:0] rel_y;

    // relative coordinates within the text box
    assign rel_x = pix_x - TEXT_X;
    assign rel_y = pix_y - TEXT_Y;

    // determine character index
    assign char_index = rel_x / (8 * SCALE);

    // determine pixel inside glyph
    assign glyph_x = (rel_x % (8 * SCALE)) / SCALE;
    assign glyph_y = (rel_y % (8 * SCALE)) / SCALE;
    
    // select which character to be rendered
    always @(*) begin
        msg_len = 0;
        ascii_char = " ";

        case (text_sel)

            TXT_START: begin
                msg_len = 5;
                case (char_index)
                    0: ascii_char = "S";
                    1: ascii_char = "T";
                    2: ascii_char = "A";
                    3: ascii_char = "R";
                    4: ascii_char = "T";
                endcase
            end

            TXT_QUIT: begin
                msg_len = 4;
                case (char_index)
                    0: ascii_char = "Q";
                    1: ascii_char = "U";
                    2: ascii_char = "I";
                    3: ascii_char = "T";
                endcase
            end

            TXT_WARNING: begin
                msg_len = 7;
                case (char_index)
                    0: ascii_char = "W";
                    1: ascii_char = "A";
                    2: ascii_char = "R";
                    3: ascii_char = "N";
                    4: ascii_char = "I";
                    5: ascii_char = "N";
                    6: ascii_char = "G";
                endcase
            end

            TXT_PAUSE: begin
                msg_len = 5;
                case (char_index)
                    0: ascii_char = "P";
                    1: ascii_char = "A";
                    2: ascii_char = "U";
                    3: ascii_char = "S";
                    4: ascii_char = "E";
                endcase
            end

            TXT_RESUME: begin
                msg_len = 6;
                case (char_index)
                    0: ascii_char = "R";
                    1: ascii_char = "E";
                    2: ascii_char = "S";
                    3: ascii_char = "U";
                    4: ascii_char = "M";
                    5: ascii_char = "E";
                endcase
            end

            TXT_TITLE: begin
                msg_len = 17;
                case (char_index)
                    0:  ascii_char = "D";
                    1:  ascii_char = "R";
                    2:  ascii_char = "I";
                    3:  ascii_char = "V";
                    4:  ascii_char = "I";
                    5:  ascii_char = "N";
                    6:  ascii_char = "G";
                    7:  ascii_char = " ";
                    8:  ascii_char = "S";
                    9:  ascii_char = "I";
                    10: ascii_char = "M";
                    11: ascii_char = "U";
                    12: ascii_char = "L";
                    13: ascii_char = "A";
                    14: ascii_char = "T";
                    15: ascii_char = "O";
                    16: ascii_char = "R";
                endcase
            end
            
            TXT_GAMEOVER : begin
                msg_len = 9;
                case (char_index)
                    0:  ascii_char = "G";
                    1:  ascii_char = "A";
                    2:  ascii_char = "M";
                    3:  ascii_char = "E";
                    4:  ascii_char = " ";
                    5:  ascii_char = "O";
                    6:  ascii_char = "V";
                    7:  ascii_char = "E";
                    8:  ascii_char = "R";
                endcase
            end

        endcase
    end
    
    wire region_on;

    assign region_on =
        (pix_x >= TEXT_X) &&
        (pix_x < TEXT_X + (msg_len * 8 * SCALE)) &&
        (pix_y >= TEXT_Y) &&
        (pix_y < TEXT_Y + (8 * SCALE));

    font_rom font_lookup (
        .ascii(ascii_char),
        .row(glyph_y),
        .bits(glyph_row_bits)
    );

    assign font_bit = glyph_row_bits[7 - glyph_x];

    assign text_on = text_enable && blink_on && region_on && font_bit;

    assign text_rgb = text_on ? text_color : 12'h000;
    
endmodule
