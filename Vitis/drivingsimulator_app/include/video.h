/**
 * video.h: Framebuffer drawing utilities
 * Written by Darren Fok
 * February 9th, 2026
 */

#ifndef VIDEO_H
#define VIDEO_H

#include <stdint.h>

/*
 * Takes red, green and blue values and converts it into a RGB color code
 * Desired format: 0x00RRGGBB
 * Source: https://www.w3schools.com/html/html_colors_hex.asp
 *
 * int r: Red value
 * int g: Green value
 * int b: Blue value
 *
 * return: RGB color code
 */
static inline uint32_t RGB(uint8_t r, uint8_t g, uint8_t b){
	return ((uint32_t)r << 16 | (uint32_t)g << 8 | (uint32_t)b);
}

// fill entire screen with one color
void fill_screen(uint32_t* frame, uint32_t color);

// draw filled rectangle
void draw_rect(uint32_t* frame, int x0, int y0, int w, int h, uint32_t color);

// draw border rectangle
void draw_border(uint32_t* frame, int x0, int y0, int w, int h, int thickness, uint32_t color);

// darken entire frame, mainly for pause overlay
void darken_frame(uint32_t* frame);

/*
 * Testing functions from milestone 0
 */
void render_vertical_lines(uint32_t* frame, int color_shift, const uint32_t* palette, int num_bars);
const uint32_t* get_test_palette();

// draw filled triangle (for blinker arrows and road)
void fill_triangle(uint32_t* frame, int x0, int y0, int x1, int y1, int x2, int y2, uint32_t color);

// background render function to put it all together
void render_game_still(uint32_t* frame);

#endif
