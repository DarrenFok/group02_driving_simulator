#include "text.h"

namespace {

const int CHAR_W = 8;
const int CHAR_H = 8;

inline void put_pixel(uint32_t* fb,
                      int screen_w,
                      int screen_h,
                      int x,
                      int y,
                      uint32_t color)
{
    if (x < 0 || x >= screen_w) return;
    if (y < 0 || y >= screen_h) return;

    fb[y * screen_w + x] = color;
}

uint8_t font8x8_row(char c, int row)
{
    switch (c) {

    case 'A':
        switch(row){
            case 0: return 0b00011000;
            case 1: return 0b00100100;
            case 2: return 0b01000010;
            case 3: return 0b01111110;
            case 4: return 0b01000010;
            case 5: return 0b01000010;
            case 6: return 0b01000010;
        } break;

    case 'D':
        switch(row){
            case 0: return 0b01111100;
            case 1: return 0b01000010;
            case 2: return 0b01000010;
            case 3: return 0b01000010;
            case 4: return 0b01000010;
            case 5: return 0b01000010;
            case 6: return 0b01111100;
        } break;

    case 'E':
        switch(row){
            case 0: return 0b01111110;
            case 1: return 0b01000000;
            case 2: return 0b01000000;
            case 3: return 0b01111100;
            case 4: return 0b01000000;
            case 5: return 0b01000000;
            case 6: return 0b01111110;
        } break;

    case 'G':
        switch(row){
            case 0: return 0b00111100;
            case 1: return 0b01000010;
            case 2: return 0b01000000;
            case 3: return 0b01001110;
            case 4: return 0b01000010;
            case 5: return 0b01000010;
            case 6: return 0b00111100;
        } break;

    case 'I':
        switch(row){
            case 0: return 0b01111100;
            case 1: return 0b00010000;
            case 2: return 0b00010000;
            case 3: return 0b00010000;
            case 4: return 0b00010000;
            case 5: return 0b00010000;
            case 6: return 0b01111100;
        } break;

    case 'L':
        switch(row){
            case 0: return 0b01000000;
            case 1: return 0b01000000;
            case 2: return 0b01000000;
            case 3: return 0b01000000;
            case 4: return 0b01000000;
            case 5: return 0b01000000;
            case 6: return 0b01111110;
        } break;

    case 'M':
        switch(row){
            case 0: return 0b01000010;
            case 1: return 0b01100110;
            case 2: return 0b01011010;
            case 3: return 0b01000010;
            case 4: return 0b01000010;
            case 5: return 0b01000010;
            case 6: return 0b01000010;
        } break;

    case 'N':
        switch(row){
            case 0: return 0b01000010;
            case 1: return 0b01100010;
            case 2: return 0b01010010;
            case 3: return 0b01001010;
            case 4: return 0b01000110;
            case 5: return 0b01000010;
            case 6: return 0b01000010;
        } break;

    case 'O':
        switch(row){
            case 0: return 0b00111100;
            case 1: return 0b01000010;
            case 2: return 0b01000010;
            case 3: return 0b01000010;
            case 4: return 0b01000010;
            case 5: return 0b01000010;
            case 6: return 0b00111100;
        } break;

    case 'P':
        switch(row){
            case 0: return 0b01111100;
            case 1: return 0b01000010;
            case 2: return 0b01000010;
            case 3: return 0b01111100;
            case 4: return 0b01000000;
            case 5: return 0b01000000;
            case 6: return 0b01000000;
        } break;

    case 'Q':
        switch(row){
            case 0: return 0b00111100;
            case 1: return 0b01000010;
            case 2: return 0b01000010;
            case 3: return 0b01000010;
            case 4: return 0b01001010;
            case 5: return 0b01000100;
            case 6: return 0b00111010;
        } break;

    case 'R':
        switch(row){
            case 0: return 0b01111100;
            case 1: return 0b01000010;
            case 2: return 0b01000010;
            case 3: return 0b01111100;
            case 4: return 0b01001000;
            case 5: return 0b01000100;
            case 6: return 0b01000010;
        } break;

    case 'S':
        switch(row){
            case 0: return 0b00111110;
            case 1: return 0b01000000;
            case 2: return 0b01000000;
            case 3: return 0b00111100;
            case 4: return 0b00000010;
            case 5: return 0b00000010;
            case 6: return 0b01111100;
        } break;

    case 'T':
        switch(row){
            case 0: return 0b01111100;
            case 1: return 0b00010000;
            case 2: return 0b00010000;
            case 3: return 0b00010000;
            case 4: return 0b00010000;
            case 5: return 0b00010000;
            case 6: return 0b00010000;
        } break;

    case 'U':
        switch(row){
            case 0: return 0b01000010;
            case 1: return 0b01000010;
            case 2: return 0b01000010;
            case 3: return 0b01000010;
            case 4: return 0b01000010;
            case 5: return 0b01000010;
            case 6: return 0b00111100;
        } break;

    case 'V':
        switch(row){
            case 0: return 0b01000010;
            case 1: return 0b01000010;
            case 2: return 0b01000010;
            case 3: return 0b01000010;
            case 4: return 0b00100100;
            case 5: return 0b00100100;
            case 6: return 0b00011000;
        } break;

    case 'W':
        switch(row){
            case 0: return 0b01000010;
            case 1: return 0b01000010;
            case 2: return 0b01000010;
            case 3: return 0b01011010;
            case 4: return 0b01011010;
            case 5: return 0b01100110;
            case 6: return 0b01000010;
        } break;

    case ' ':
        return 0;
    }

    return 0;
}

const char* message_string(TextMessage msg)
{
    switch(msg){
        case TEXT_START: return "START";
        case TEXT_PAUSE: return "PAUSE";
        case TEXT_RESUME: return "RESUME";
        case TEXT_QUIT: return "QUIT";
        case TEXT_DRIVING_SIMULATOR: return "DRIVING SIMULATOR";
        case TEXT_WARNING: return "WARNING";
    }
    return "";
}

}

void draw_text_char(uint32_t* fb,
                    int screen_w,
                    int screen_h,
                    int x,
                    int y,
                    uint32_t color,
                    char c,
                    int scale)
{
    for(int row = 0; row < CHAR_H; row++){
        uint8_t bits = font8x8_row(c, row);

        for(int col = 0; col < CHAR_W; col++){
            if(bits & (1 << (7 - col))){
                for(int sy = 0; sy < scale; sy++){
                    for(int sx = 0; sx < scale; sx++){
                        put_pixel(fb,
                                  screen_w,
                                  screen_h,
                                  x + col*scale + sx,
                                  y + row*scale + sy,
                                  color);
                    }
                }
            }
        }
    }
}

void draw_text_string(uint32_t* fb,
                      int screen_w,
                      int screen_h,
                      int x,
                      int y,
                      uint32_t color,
                      const char* str,
                      int scale)
{
    int cursor = x;

    for(const char* p = str; *p; ++p){
        draw_text_char(fb, screen_w, screen_h, cursor, y, color, *p, scale);
        cursor += CHAR_W * scale;
    }
}

void draw_text_message(uint32_t* fb,
                       int screen_w,
                       int screen_h,
                       int x,
                       int y,
                       uint32_t color,
                       TextMessage msg,
                       int scale)
{
    draw_text_string(fb,
                     screen_w,
                     screen_h,
                     x,
                     y,
                     color,
                     message_string(msg),
                     scale);
}
