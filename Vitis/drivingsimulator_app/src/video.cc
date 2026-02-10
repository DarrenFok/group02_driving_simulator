/**
 * video.cpp: Framebuffer drawing utilities
 * Written by Darren Fok
 * Feb 2026
 */

#include "video.h"
#include "config.h"     // W, H, NUM_BARS

#include <algorithm>    // std::min/std::max

/**
 * ================
 * Helper Functions
 * ================
 */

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
 * Render game still, including UI, blinker arrows, grass, road and sky
 */
void render_game_still(uint32_t* frame){
	// 1) fill screen entirely with black (UI border)
	fill_screen(frame, COL_BLACK);

	const int UI_TOP_H = 90;
	const int UI_BOT_H = 90;
	const int MARGIN_X = 70;

	// Playfield bounds
	const int px0 = MARGIN_X;
	const int px1 = W - MARGIN_X - 1;
	const int py0 = UI_TOP_H;
	const int py1 = H - UI_BOT_H - 1;

	const int play_w = px1 - px0 + 1;
	const int play_h = py1 - py0 + 1;

	// 2) blue sky strip
	int sky_h = play_h / 6;
	draw_rect(frame, px0, py0, play_w, sky_h, COL_SKY);

	// horizontal black line dividing sky and grass/road
	int y_horizon = py0 + sky_h;

	// road perspective points
	int left_horizon_x = px0 + (int)(play_w * 0.18);
	int right_horizon_x = px0 + (int)(play_w * 0.65);

	// 3) grass triangles
	fill_triangle(frame, px0, y_horizon, px0, (py0 + (py1-py0)/2), left_horizon_x, y_horizon, COL_GRASS);
	fill_triangle(frame, right_horizon_x, y_horizon, px1, py1, px1, y_horizon, COL_GRASS);

	// 4) road trapezoid
//	int road_bottom_left = px0 + (int)(play_w * 0.05);
//	int road_bottom_right = px0 + (int)(play_w * 0.95);


	// TODO: This section is static, and not much logic for moving, need to implement logic eventually to allow it to shift perspective
	// top triangle
	fill_triangle(frame, left_horizon_x, y_horizon, right_horizon_x, y_horizon, px1, py1, COL_ROAD);
	// middle triangle
	fill_triangle(frame, left_horizon_x, y_horizon, px0, (py0 + (py1-py0)/2), px1, py1, COL_ROAD);
	// bottom triangle
	fill_triangle(frame, px0, (py0 + (py1-py0)/2), px0, py1, px1, py1, COL_ROAD);

	// 5) lane line
	int xA = px0 + (int)(play_w * 0.35);
	int yA = y_horizon;
	int xB = px0 + (int)(play_w * 0.15);
	int yB = py1 - 10;

	for(int i = 0; i < 200; i++){
		float t = (float)i / 199.0f;
		int x = (int)(xA + t *(xB - xA));
		int y = (int)(yA + t *(yB - yA));

		draw_rect(frame, x, y, 3, 10, COL_WHITE);
	}

	// 6) blinker arrows
	int ay = UI_TOP_H / 2;
	int arrow_h = 40;
	int arrow_w = 70;

	// left arrow
	fill_triangle(frame, 30, ay, 30+arrow_w, ay-arrow_h, 30+arrow_w, ay+arrow_h, COL_ARROW);
	draw_rect(frame, 30+arrow_w, ay-12, 60, 24, COL_ARROW);

	// right arrow
	fill_triangle(frame, W-30, ay, W-30-arrow_w, ay-arrow_h, W-30-arrow_w, ay+arrow_h, COL_ARROW);
	draw_rect(frame, W-30-arrow_w-60, ay-12, 60, 24, COL_ARROW);

	// 7) draw border around playfield
	draw_border(frame, px0, py0, play_w, play_h, 2, RGB(10,10,10));
}
