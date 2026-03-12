#ifndef TEXT_H
#define TEXT_H

#include <stdint.h>

// predefined messages
enum TextMessage {
    TEXT_START = 0,
    TEXT_PAUSE,
    TEXT_RESUME,
    TEXT_QUIT,
    TEXT_DRIVING_SIMULATOR,
    TEXT_WARNING
};

// draw predefined message
void draw_text_message(uint32_t* framebuffer,
                       int screen_w,
                       int screen_h,
                       int x,
                       int y,
                       uint32_t color,
                       TextMessage msg,
                       int scale);

// draw arbitrary string
void draw_text_string(uint32_t* framebuffer,
                      int screen_w,
                      int screen_h,
                      int x,
                      int y,
                      uint32_t color,
                      const char* str,
                      int scale);

// draw single character
void draw_text_char(uint32_t* framebuffer,
                    int screen_w,
                    int screen_h,
                    int x,
                    int y,
                    uint32_t color,
                    char c,
                    int scale);

#endif
