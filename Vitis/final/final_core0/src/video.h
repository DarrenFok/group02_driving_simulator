/**
 * video.h: Framebuffer drawing utilities
 * Written by Darren Fok
 * February 9th, 2026
 */

#ifndef VIDEO_H
#define VIDEO_H

#include <stdint.h>
#include <obstacle_pos.h>

// fill entire screen with one color
void fill_screen(uint32_t* frame, uint32_t color);

// draw filled rectangle
void draw_rect(uint32_t* frame, int x0, int y0, int w, int h, uint32_t color);

// draw border rectangle for highlighting menu boxes
void draw_border(uint32_t* frame, int x0, int y0, int w, int h, int thickness, uint32_t color);

// darken entire frame, mainly for pause overlay
void darken_frame(uint32_t* frame);

int get_lane_divider_x_near_car();

// draw filled triangle (for blinker arrows and road)
void fill_triangle(uint32_t* frame, int x0, int y0, int x1, int y1, int x2, int y2, uint32_t color);

// background render function to put it all together
void render_game_hud(uint32_t* frame);
void render_game_border(uint32_t* frame);
void render_game_still(uint32_t* frame);
void render_game_blinker_arrows(uint32_t* frame, bool left_vis, bool right_vis);
void render_car_hitbox(uint32_t* frame);
void get_car_hitbox(int &x0, int &y0, int &x1, int &y1);

// draw_sprite
void draw_sprite(uint32_t* frame, int x, int y, const uint32_t* sprite, int w, int h, int scale);

#endif
