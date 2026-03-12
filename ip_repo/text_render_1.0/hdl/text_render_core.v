`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 03/12/2026 01:20:06 AM
// Design Name: 
// Module Name: text_render_core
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

module text_render_core #(
    parameter integer SCREEN_W = 1280,
    parameter integer SCREEN_H = 1024,
    parameter integer CHAR_W   = 8,
    parameter integer CHAR_H   = 8,
    parameter integer SCALE    = 2
)(
    input  wire        clk,
    input  wire        rstn,
    input  wire        start,

    input  wire [31:0] framebuffer_base,
    input  wire [15:0] text_x,
    input  wire [15:0] text_y,
    input  wire [31:0] text_color,
    input  wire [2:0]  message_sel,

    output reg         busy,
    output reg         done,

    output reg         wr_en,
    output reg [31:0]  wr_addr,
    output reg [31:0]  wr_data
);

    localparam ST_IDLE      = 3'd0;
    localparam ST_LOAD_CHAR = 3'd1;
    localparam ST_LOAD_ROW  = 3'd2;
    localparam ST_CHECK_BIT = 3'd3;
    localparam ST_WRITE     = 3'd4;
    localparam ST_NEXT      = 3'd5;
    localparam ST_DONE      = 3'd6;

    reg [2:0] state;

    reg [4:0] char_idx;
    reg [2:0] row_idx;
    reg [2:0] col_idx;

    reg [3:0] scale_x;
    reg [3:0] scale_y;

    reg [7:0] current_char;
    reg [7:0] glyph_row_bits;

    reg [15:0] draw_x;
    reg [15:0] draw_y;

    reg        start_d;

    wire       start_pulse;
    wire [7:0] rom_char_code;
    wire [4:0] rom_msg_len;
    wire [7:0] font_row_bits;
    wire       in_bounds;

    assign start_pulse = start & ~start_d;
    assign in_bounds   = (draw_x < SCREEN_W) && (draw_y < SCREEN_H);

    // message lookup
    text_render_message_rom u_msg_rom (
        .message_sel(message_sel),
        .char_idx(char_idx),
        .char_code(rom_char_code),
        .msg_len(rom_msg_len)
    );

    // font lookup
    text_render_font u_font (
        .char_code(current_char),
        .row_idx(row_idx),
        .row_bits(font_row_bits)
    );

    always @(posedge clk) begin
        if (!rstn) begin
            state          <= ST_IDLE;
            char_idx       <= 5'd0;
            row_idx        <= 3'd0;
            col_idx        <= 3'd0;
            scale_x        <= 4'd0;
            scale_y        <= 4'd0;
            current_char   <= 8'd32; // space
            glyph_row_bits <= 8'd0;
            draw_x         <= 16'd0;
            draw_y         <= 16'd0;
            busy           <= 1'b0;
            done           <= 1'b0;
            wr_en          <= 1'b0;
            wr_addr        <= 32'd0;
            wr_data        <= 32'd0;
            start_d        <= 1'b0;
        end
        else begin
            start_d <= start;

            // defaults each cycle
            wr_en <= 1'b0;
            done  <= 1'b0;

            case (state)

                ST_IDLE: begin
                    busy <= 1'b0;

                    if (start_pulse) begin
                        busy     <= 1'b1;
                        char_idx <= 5'd0;
                        row_idx  <= 3'd0;
                        col_idx  <= 3'd0;
                        scale_x  <= 4'd0;
                        scale_y  <= 4'd0;
                        state    <= ST_LOAD_CHAR;
                    end
                end

                ST_LOAD_CHAR: begin
                    if (char_idx < rom_msg_len) begin
                        current_char <= rom_char_code;
                        row_idx      <= 3'd0;
                        col_idx      <= 3'd0;
                        scale_x      <= 4'd0;
                        scale_y      <= 4'd0;
                        state        <= ST_LOAD_ROW;
                    end
                    else begin
                        state <= ST_DONE;
                    end
                end

                ST_LOAD_ROW: begin
                    glyph_row_bits <= font_row_bits;
                    col_idx        <= 3'd0;
                    scale_x        <= 4'd0;
                    scale_y        <= 4'd0;
                    state          <= ST_CHECK_BIT;
                end

                ST_CHECK_BIT: begin
                    draw_x <= text_x + (char_idx * CHAR_W * SCALE) + (col_idx * SCALE) + scale_x;
                    draw_y <= text_y + (row_idx * SCALE) + scale_y;

                    if (glyph_row_bits[7 - col_idx]) begin
                        state <= ST_WRITE;
                    end
                    else begin
                        state <= ST_NEXT;
                    end
                end

                ST_WRITE: begin
                    if (in_bounds) begin
                        wr_addr <= framebuffer_base +
                                   ((((draw_y * SCREEN_W) + draw_x)) << 2);
                        wr_data <= text_color;
                        wr_en   <= 1'b1;
                    end
                    state <= ST_NEXT;
                end

                ST_NEXT: begin
                    if (scale_x < (SCALE - 1)) begin
                        scale_x <= scale_x + 1'b1;
                        state   <= ST_CHECK_BIT;
                    end
                    else begin
                        scale_x <= 4'd0;

                        if (scale_y < (SCALE - 1)) begin
                            scale_y <= scale_y + 1'b1;
                            state   <= ST_CHECK_BIT;
                        end
                        else begin
                            scale_y <= 4'd0;

                            if (col_idx < (CHAR_W - 1)) begin
                                col_idx <= col_idx + 1'b1;
                                state   <= ST_CHECK_BIT;
                            end
                            else begin
                                col_idx <= 3'd0;

                                if (row_idx < (CHAR_H - 1)) begin
                                    row_idx <= row_idx + 1'b1;
                                    state   <= ST_LOAD_ROW;
                                end
                                else begin
                                    char_idx <= char_idx + 1'b1;
                                    state    <= ST_LOAD_CHAR;
                                end
                            end
                        end
                    end
                end

                ST_DONE: begin
                    busy  <= 1'b0;
                    done  <= 1'b1;
                    state <= ST_IDLE;
                end

                default: begin
                    state <= ST_IDLE;
                end
            endcase
        end
    end

endmodule
