/**
 * video.cpp: Framebuffer drawing utilities
 * Written by Darren Fok
 * Feb 2026
 */

#include "video.h"

#include <algorithm>    // std::min/std::max
#include "config.h"     // W, H, NUM_BARS
#include "game.h"
#include "assets/sprite_car.h"
#include "assets/sprite_cone.h"
#include "assets/sprite_sign.h"
#include "assets/sprite_tire.h"

#include <xil_printf.h>

static const int UI_TOP_H = 90;
static const int UI_BOT_H = 90;
static const int MARGIN_X = 70;

extern int drive_speed;
extern int drive_odometer;
extern bool drive_gas_on;
extern bool drive_brake_on;
/**
 * ================
 * Helper Functions
 * ================
 */

// playfield rectangle
static inline void get_playfield_rect(int &px0,int &py0,int &pw,int &ph){
    px0 = MARGIN_X;
    int px1 = W - MARGIN_X - 1;
    py0 = UI_TOP_H;
    int py1 = H - UI_BOT_H - 1;
    pw = px1 - px0 + 1;
    ph = py1 - py0 + 1;
}

// white line on road
int get_lane_divider_x_near_car(){
    int px0, py0, play_w, play_h;
    get_playfield_rect(px0, py0, play_w, play_h);

    int px1 = px0 + play_w - 1;
    int py1 = py0 + play_h - 1;

    int sky_h = play_h / 6;
    int y_horizon = py0 + sky_h;

    const int midX = (px0 + px1) / 2;

    const int halfW_far  = (int)(play_w * 0.18f);
    const int halfW_near = (int)(play_w * 0.48f);

    // pick a row near the bottom where the car visually is
    int y = py1 - 40;

    float t = (float)(y - y_horizon) / (float)(py1 - y_horizon);
    if(t < 0.0f) t = 0.0f;
    if(t > 1.0f) t = 1.0f;

    int halfW = (int)(halfW_far * (1.0f - t) + halfW_near * t);

    int car_x = drive_car_x;

    const float steer_min = 0.05f;
    float steer = steer_min + (1.0f - steer_min) * t;

    int cx = midX + (int)(car_x * steer);

    // white divider center
    return cx;
}

// arrow geometry (same as your render_game_still)
static const int ARROW_Y  = UI_TOP_H / 2;
static const int ARROW_H  = 40;
static const int ARROW_W  = 70;
static const int ARROW_PAD = 6;

static inline void arrow_left_rect(int &x0,int &y0,int &w,int &h){
    int minx = 30;
    int maxx = 30 + ARROW_W + 60;
    int miny = ARROW_Y - ARROW_H;
    int maxy = ARROW_Y + ARROW_H;
    x0 = minx - ARROW_PAD;
    y0 = miny - ARROW_PAD;
    w  = (maxx - minx + 1) + 2*ARROW_PAD;
    h  = (maxy - miny + 1) + 2*ARROW_PAD;
}

static inline void arrow_right_rect(int &x0,int &y0,int &w,int &h){
    int minx = W - 30 - ARROW_W - 60;
    int maxx = W - 30;
    int miny = ARROW_Y - ARROW_H;
    int maxy = ARROW_Y + ARROW_H;
    x0 = minx - ARROW_PAD;
    y0 = miny - ARROW_PAD;
    w  = (maxx - minx + 1) + 2*ARROW_PAD;
    h  = (maxy - miny + 1) + 2*ARROW_PAD;
}

static inline void swap_int(int &a, int &b){
	int t = a;
	a = b;
	b = t;
}

/**
 * Darken a single pixel
 * uint32_t c: A RGB color value
 */
static inline uint32_t darken_pixel(uint32_t c){
	// grab individual rgb values
	uint32_t r = (c >> 16) & 0xFF;
	uint32_t g = (c >> 8) & 0xFF;
	uint32_t b = c & 0xFF;

	// right shift each value to make each value darker
	r >>= 1;
	g >>= 1;
	b >>= 1;

	// reconstruct RGB hex value
	return (r << 16) | (g << 8) | b;
}

/**
 * Draws a horizontal span of pixels from xL (left x) to xR (right x) on row y with single color
 */
static inline void draw_hspan(uint32_t* frame, int y, int xL, int xR, uint32_t color){
	if(y < 0 || y >= H) return; // reject invalid y value

	if(xL > xR) swap_int(xL, xR); // ensure xL is left or xR, correct if not

	if(xR < 0 || xL >= W) return; // reject invalid x value

	// clamp left and right x
	if(xL < 0) xL = 0;
	if(xR >= W) xR = W-1;

	uint32_t* row = frame + y * W; // compute pointer to correct row
	for(int x = xL; x <= xR; x++){
		row[x] = color;
	}
}


/**
 * ================
 * Basic Primitives
 * ================
 */

/*
 * Fills entire screen with chosen color
 */
void fill_screen(uint32_t* frame, uint32_t color){
	for(int i = 0; i < W * H; i++){
		frame[i] = color;
	}
}

/**
 * Draw a rectangle of a certain color with the given coordinates
 */
void draw_rect(uint32_t* frame, int x0, int y0, int w, int h, uint32_t color){
	if(w <= 0 || h <= 0) return; // clamp and ensure values are positive

	// clip rectangle to screen bounds
	if(x0 < 0){
		w += x0;
		x0 = 0;
	}

	if(y0 < 0){
		h += y0;
		y0 = 0;
	}

	if(x0 + w > W) w = W-x0;
	if(y0 + h > H) h = H-y0;

	// if screen bounding still results in value that are not positive, then return
	if(w <= 0 || h <= 0) return;

	// draw
	for(int y = y0; y < y0 + h; y++){
		uint32_t* row = frame + (y * W);
		for(int x = x0; x < x0 + w; x++){
			row[x] = color;
		}
	}
}

void draw_border(uint32_t* frame, int x0, int y0, int w, int h, int thickness, uint32_t color){
	if(w <= 0 || h <= 0 || thickness <= 0) return; // ensure valid w, h, and thickness values

	// top
	draw_rect(frame, x0, y0, w, thickness, color);
	// bottom
	draw_rect(frame, x0, y0 + h - thickness, w, thickness, color);
	// left
	draw_rect(frame, x0, y0, thickness, h, color);
	//right
	draw_rect(frame, x0 + w - thickness, y0, thickness, h, color);
}

void darken_frame(uint32_t* frame){
	for(int i = 0; i < W * H; i++){
		frame[i] = darken_pixel(frame[i]);
	}
}

/**
 * ===========================================
 * Leftover testing functions from milestone 0
 * ===========================================
 */

static const uint32_t test_palette[5] = {
		RGB(255, 0, 0), // red
		RGB(255, 255, 0), // yellow
		RGB(0, 255, 0), // green
		RGB(0, 0, 255), // blue
		RGB(255, 0, 255) // magenta
};

const uint32_t* get_test_palette(){
	return test_palette;
}


/*
 * Function to draw the vertical color lines
 *
 * uint32_t* frame: Points to the first pixel of the frame buffer
 * int color_shift: How many positions to shift each color (depending on left or right button press)
 * uint32_t* The array of RGB values of each color being displayed
 * int num_bars: The number of bars (for the demo, it'll be 5)
 */
void render_vertical_lines(uint32_t* frame, int color_shift, const uint32_t* palette, int num_bars){

	int bar_width = W / num_bars; // width of bar in pixels
	if(bar_width <= 0){  // error handling in case a negative value is given for the bar_width, set to default of 1 pixel
		bar_width = 1;
	}

	// bounding shift within [0, num_bars-1]
	color_shift = color_shift % num_bars;
	if(color_shift < 0){
		color_shift += num_bars;
	}

	// loop through every pixel
	for(int y = 0; y < H; y++){ // vertical pixel loop
		uint32_t* row = frame + y * W;

		for(int x = 0; x < W; x++){ // horizontal pixel loop
			int bar_idx = x / bar_width; //calculate which bar index

			if(bar_idx >= num_bars){ // bound bar index
				bar_idx = num_bars - 1;
			}

			int color_idx = (bar_idx - color_shift) % num_bars; // calculate the new color of the bar
																// modulo to ensure wrap and not go above num_bars

			if(color_idx < 0){ // modulo can result in negative, ensure that it wraps properly
				color_idx += num_bars;
			}

			// render
			row[x] = test_palette[color_idx];

		}
	}
}

/**
 * Draw a filled triangle
 */
void fill_triangle(uint32_t* frame, int x0, int y0, int x1, int y1, int x2, int y2, uint32_t color){
	// sort vertices to ensure its in order of y0 <= y1 <= 2
	if(y0 > y1){ swap_int(y0, y1); swap_int(x0, x1); }
	if(y1 > y2){ swap_int(y1, y2); swap_int(x1, x2); }
	if(y0 > y1){ swap_int(y0, y1); swap_int(x0, x1); }

	if(y0 == y2) return; // degenerate, since triangle has no height, meaning no area

	// interpolate function, only needed within this function, so keep here
	/**
	 * Performs a linear interpolation
	 * Source: https://www.geeksforgeeks.org/maths/linear-interpolation-formula/
	 */
	auto interp = [](int xA, int yA, int xB, int yB, int y)->float{
		if(yB == yA) return (float)xA;
	    return xA + (float)(xB - xA) * (float)(y - yA) / (float)(yB - yA);
	};

	// render upper half
	for(int y = y0; y <= y1; y++){
		float xa = interp(x0, y0, x2, y2, y);
		float xb = interp(x0, y0, x1, y1, y);
		draw_hspan(frame, y, (int)xa, (int)xb, color);
	}

	// render lower half
	for(int y = y1; y <= y2; y++){
		float xa = interp(x0, y0, x2, y2, y);
		float xb = interp(x1, y1, x2, y2, y);
		draw_hspan(frame, y, (int)xa, (int)xb, color);
	}
}

/**
 * Functions to draw 7-segment display
 */

// sources: https://cplusplus.com/forum/general/235116/
//			https://www.geeksforgeeks.org/digital-logic/seven-segment-displays/

static void draw_segment_h(uint32_t* frame, int x, int y, int w, int t, uint32_t col){
    draw_rect(frame, x, y, w, t, col);
}

static void draw_segment_v(uint32_t* frame, int x, int y, int t, int h, uint32_t col){
    draw_rect(frame, x, y, t, h, col);
}

static void draw_digit_7seg(uint32_t* frame, int x, int y, int scale, int digit, uint32_t on_col, uint32_t off_col){
    // segment sizes
    int t = 3 * scale;      // thickness
    int w = 14 * scale;     // horizontal length
    int h = 18 * scale;     // vertical length

    // segment positions
    //   a
    // f   b
    //   g
    // e   c
    //   d

    bool a=0,b=0,c=0,d=0,e=0,f=0,g=0;

    switch(digit){
        case 0: a=b=c=d=e=f=1; break;
        case 1: b=c=1; break;
        case 2: a=b=d=e=g=1; break;
        case 3: a=b=c=d=g=1; break;
        case 4: b=c=f=g=1; break;
        case 5: a=c=d=f=g=1; break;
        case 6: a=c=d=e=f=g=1; break;
        case 7: a=b=c=1; break;
        case 8: a=b=c=d=e=f=g=1; break;
        case 9: a=b=c=d=f=g=1; break;
        default: break;
    }

    uint32_t ca = a ? on_col : off_col;
    uint32_t cb = b ? on_col : off_col;
    uint32_t cc = c ? on_col : off_col;
    uint32_t cd = d ? on_col : off_col;
    uint32_t ce = e ? on_col : off_col;
    uint32_t cf = f ? on_col : off_col;
    uint32_t cg = g ? on_col : off_col;

    // a
    draw_segment_h(frame, x + t,         y,             w, t, ca);
    // b
    draw_segment_v(frame, x + t + w,     y + t,         t, h, cb);
    // c
    draw_segment_v(frame, x + t + w,     y + 2*t + h,   t, h, cc);
    // d
    draw_segment_h(frame, x + t,         y + 2*t + 2*h, w, t, cd);
    // e
    draw_segment_v(frame, x,             y + 2*t + h,   t, h, ce);
    // f
    draw_segment_v(frame, x,             y + t,         t, h, cf);
    // g
    draw_segment_h(frame, x + t,         y + t + h,     w, t, cg);
}

static void draw_number_7seg(uint32_t* frame, int x, int y, int scale,
                             int value, int digits,
                             uint32_t on_col, uint32_t off_col)
{
    if (value < 0) value = 0;

    int place_div = 1;
    for (int i = 1; i < digits; i++) place_div *= 10;

    int digit_w = (14 * scale) + 2 * (3 * scale);   // total digit width
    int spacing = 6 * scale;

    for (int i = 0; i < digits; i++) {
        int d = (value / place_div) % 10;
        draw_digit_7seg(frame, x + i * (digit_w + spacing), y, scale, d, on_col, off_col);
        place_div /= 10;
    }
}

/**
 * End of 7-segment display
 */

// drawing sprites
void draw_sprite(uint32_t* frame, int x, int y, const uint32_t* sprite, int w, int h, int scale)
{
	// if not scale just make scale=1
	if (scale <= 1 ){
		scale = 1;
	}

    for(int j = 0; j < h; j++){
        for(int i = 0; i < w; i++){
            uint32_t color = sprite[j * w + i];

            if(color == SPRITE_TRANSPARENT) continue;

            int base_x = x + i * scale;
            int base_y = y + j * scale;

            if (scale == 1) {
            	if (base_x >= 0 && base_x < W && base_y >=0 && base_y < H){
            		frame[base_y * W + base_x] = color;
            	}
            } else {
				for(int scale_y = 0; scale_y < scale; scale_y++){
					for(int scale_x = 0; scale_x < scale; scale_x++){
						int px = base_x + scale_x;
						int py = base_y + scale_y;

						if(px >= 0 && px < W && py >= 0 && py < H){
							frame[py * W + px] = color;
						}
					}
				}
            }
        }
    }
}

void render_game_hud(uint32_t* frame){

    // clear HUD strips
    draw_rect(frame, 0, 0, W, UI_TOP_H, COL_BLACK);
    draw_rect(frame, 0, H - UI_BOT_H, W, UI_BOT_H, COL_BLACK);

    // highlighting 7 seg
    uint32_t show_speed = RGB(255, 0, 0);
    uint32_t hide_speed = RGB(60, 20, 20);

    uint32_t show_odo = RGB(0, 255, 180);
	uint32_t hide_odo = RGB(20, 60, 50);

	int hud_y = H - UI_BOT_H + 20;

    // speed: 3 digits
    int speed_val = drive_speed;
    if (speed_val > 999){
    	speed_val = 999;
    }
    int speed_x = W/2 - 140;
    draw_number_7seg(frame, speed_x, hud_y, 1, speed_val, 3, show_speed, hide_speed);

    // odometer: 6 digits
	int odo_val = drive_odometer % 1000000;
	int odo_x = speed_x + 170;
	draw_number_7seg(frame, odo_x, hud_y, 1, odo_val, 6, show_odo, hide_odo);
}

void render_game_border(uint32_t* frame){
    // Entire screen black (HUD bars + outside frame)
    fill_screen(frame, COL_BLACK);

    // Draw border around playfield
    int px0, py0, pw, ph;
    get_playfield_rect(px0, py0, pw, ph);
    draw_border(frame, px0, py0, pw, ph, 2, RGB(10,10,10));

    // HUD text will go here later
}

/**
 * Render game still, including UI, blinker arrows, grass, road and sky
 */
void render_game_still(uint32_t* frame){
    int px0, py0, play_w, play_h;
    get_playfield_rect(px0, py0, play_w, play_h);

    // sky
    int sky_h = play_h / 6;
    draw_rect(frame, px0, py0, play_w, sky_h, COL_SKY);

    int y_horizon = py0 + sky_h;

    int left_horizon_x  = px0 + (int)(play_w * 0.18);
    int right_horizon_x = px0 + (int)(play_w * 0.65);
    int py1 = py0 + play_h - 1;
    int px1 = px0 + play_w - 1;

    // grass
//    fill_triangle(frame, px0, y_horizon,
//                        px0, (py0 + (py1 - py0)/2),
//                        left_horizon_x, y_horizon, COL_GRASS);
//
//    fill_triangle(frame, right_horizon_x, y_horizon,
//                        px0 + play_w - 1, py1,
//                        px0 + play_w - 1, y_horizon, COL_GRASS);
//
//    // road
//    fill_triangle(frame, left_horizon_x, y_horizon,
//                        right_horizon_x, y_horizon,
//                        px0 + play_w - 1, py1, COL_ROAD);
//
//    fill_triangle(frame, left_horizon_x, y_horizon,
//                        px0, (py0 + (py1-py0)/2),
//                        px0 + play_w - 1, py1, COL_ROAD);
//
//    fill_triangle(frame, px0, (py0 + (py1-py0)/2),
//                        px0, py1,
//                        px0 + play_w - 1, py1, COL_ROAD);
//
//    // lane line (same as your code)
//    int xA = px0 + (int)(play_w * 0.35);
//    int yA = y_horizon;
//    int xB = px0 + (int)(play_w * 0.15);
//    int yB = py1 - 10;
//
//    for(int i = 0; i < 200; i++){
//        float t = (float)i / 199.0f;
//        int x = (int)(xA + t*(xB - xA));
//        int y = (int)(yA + t*(yB - yA));
//        draw_rect(frame, x, y, 3, 10, COL_WHITE);
//    }

    // playfield center
	const int midX = (px0 + px1) / 2;

	// road perspectives
	const int halfW_far  = (int)(play_w * 0.18f); // near horizon
	const int halfW_near = (int)(play_w * 0.48f); // near bottom

	// Read driving state from game.cc
	int car_x = drive_car_x;
	int drive = drive_forward;

	for(int y = y_horizon; y <= py1; y++){
		float t = (float)(y - y_horizon) / (float)(py1 - y_horizon); // 0..1

		// road widens toward bottom
		int halfW = (int)(halfW_far * (1.0f - t) + halfW_near * t);

		// road centerline starts at midX (then steering shifts it)
		int base = midX;

		// steering factor to create perspective
		const float steer_min = 0.05f;
		float steer = steer_min + (1.0f - steer_min) * t;

		// cx is the *world/road center* (camera shift)
		int cx = base + (int)(car_x * steer);

		// raw road edges (NOT clamped)
		int xL_raw = cx - halfW;
		int xR_raw = cx + halfW;

		// clip to playfield only for drawing
		int xL = std::max(xL_raw, px0);
		int xR = std::min(xR_raw, px1);

		// If the road is completely off-screen, it's all grass
		if (xL > px1 || xR < px0) {
			draw_hspan(frame, y, px0, px1, COL_GRASS);
		} else {
			// grass | road | grass using the CLIPPED edges
			if (xL > px0) draw_hspan(frame, y, px0, xL - 1, COL_GRASS);
			draw_hspan(frame, y, xL, xR, COL_ROAD);
			if (xR < px1) draw_hspan(frame, y, xR + 1, px1, COL_GRASS);

			// dashed line -- keep here for now
			//	    bool dashOn = (((scroll >> 2) + (y >> 3)) & 1) == 0;

			// white line on road
			int lineHalf = 2;
			int a = cx - lineHalf;
			int b = cx + lineHalf;

			if (a < xL) a = xL;
			if (b > xR) b = xR;
			if (a <= b) draw_hspan(frame, y, a, b, COL_WHITE);
		}

//		// rectangle box to help visually confirm driving forward motion
//		int fwd_Y = (drive >> 1) % (py1 - y_horizon);
//		int rect_y = y_horizon + fwd_Y;
//		int rect_w = 30;
//		int rect_h = 20;
////	    int cx = (px0 + px1) / 2;
//		int rect_x = cx - rect_w / 2;
//		draw_rect(frame, rect_x, rect_y, rect_w, rect_h, COL_WHITE);

	}
}

void render_game_blinker_arrows(uint32_t* frame, bool left_vis, bool right_vis)
{
    const int UI_TOP_H = 90;
    const int ay = UI_TOP_H / 2;
    const int arrow_h = 40;
    const int arrow_w = 70;

    // padding so we fully clear the arrow drawings
    const int pad = 4;

    // left arrow background
    {
        const int x0 = 30 - pad;
        const int y0 = (ay - arrow_h) - pad;
        const int w  = (arrow_w + 60) + 2*pad;
        const int h  = (2*arrow_h) + 2*pad + 1;
        draw_rect(frame, x0, y0, w, h, COL_BLACK);
    }

    // right arrow background
    {
        const int x0 = (W - 30 - arrow_w - 60) - pad;
        const int y0 = (ay - arrow_h) - pad;
        const int w  = (arrow_w + 60) + 2*pad;
        const int h  = (2*arrow_h) + 2*pad + 1;
        draw_rect(frame, x0, y0, w, h, COL_BLACK);
    }

    // check visibility of arrow before rendering
    if(left_vis){
        // left arrow head
        fill_triangle(frame,
            30, ay,
            30 + arrow_w, ay - arrow_h,
            30 + arrow_w, ay + arrow_h,
            COL_ARROW);

        // left arrow tail
        draw_rect(frame,
            30 + arrow_w,
            ay - 12,
            60,
            24,
            COL_ARROW);
    }

    if(right_vis){
        // right arrow head
        fill_triangle(frame,
            W - 30, ay,
            W - 30 - arrow_w, ay - arrow_h,
            W - 30 - arrow_w, ay + arrow_h,
            COL_ARROW);

        // right arrow tail
        draw_rect(frame,
            W - 30 - arrow_w - 60,
            ay - 12,
            60,
            24,
            COL_ARROW);
    }
}

/**
 * Gets the hit box of the car for collision checking
 */
void get_car_hitbox(int &x0, int &y0, int &x1, int &y1){
    const int scale = 10;

    // sprite size after scaling
    int spr_w = CAR_W * scale;
    int spr_h = CAR_H * scale;

    // keep the old reference box only to position the sprite
    const int REF_W = 240;
    const int REF_H = 70;
    const int REF_CENTER_X = W / 2;
    const int REF_CENTER_Y = 900;

    int ref_x0 = REF_CENTER_X - REF_W / 2;
    int ref_y0 = REF_CENTER_Y - REF_H / 2;
    int ref_x1 = ref_x0 + REF_W - 1;
    int ref_y1 = ref_y0 + REF_H - 1;

    // same horizontal centering logic as before
    int spr_x = ref_x0 + ((ref_x1 - ref_x0 + 1) - spr_w) / 2;

    // same vertical placement logic as before
    int base_y = ref_y1 - spr_h - 20;

    // same bounce logic as rendering
    int bounce = 0;
    if(drive_speed > 0){
        bounce = (drive_forward / 10) % 3;
    }

    int spr_y = base_y + bounce;

    // physical hitbox now matches rendered sprite box
    x0 = spr_x;
    y0 = spr_y;
    x1 = spr_x + spr_w - 1;
    y1 = spr_y + spr_h - 1;
}

/**
 * Render car hit box
 */
void render_car_hitbox(uint32_t* frame){
    int x0, y0, x1, y1;
    const int scale = 10;

    get_car_hitbox(x0, y0, x1, y1);

    draw_sprite(frame, x0, y0, car_sprite, CAR_W, CAR_H, scale);
    draw_border(frame, x0, y0, x1 - x0 + 1, y1 - y0 + 1, 3, RGB(255, 255, 0));
}
