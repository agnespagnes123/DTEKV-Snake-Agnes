#ifndef __DRAW_H__
#define __DRAW_H__

#include "vga.h"

/* RGB color on the board is represented in 8-bits. 
 * Red occupies bit 5-7 and is represented by three bits.
 * Green occupies bit 2-4 and is represented by three bits.
 * Blue occupies bit 0-1 and is represented by two bits.
 * This means that the maximum value for red and green is 7, and for blue is 4.
 */
#define COLOR(r, g, b) (uint8_t)( ( r << 5 ) | ( g << 2 ) | b )

/* If you want to save a color that you use often, such as the color of
   an apple or the color of the snake, do the following:
 * #define APPLE_RED COLOR(7, 0, 0)
 * When using them, simply put APPLE_RED as the _Color parameter.
 * Put these define statements at the advised location in main.c.
 */

/**
 * @brief Represents a point on the screen.
 */
typedef struct {
    /**
     * @brief The X coordinate.
     */
    uint8_t _X;

    /**
     * @brief The Y coordinate.
     */
    uint8_t _Y;
} point;

/**
 * @brief Draws a square in a cell.
 * @param _Screen A pointer to the screen to draw to.
 * @param _X The X coordinate of the cell.
 * @param _Y The Y coordinate of the cell.
 * @param _Color The color of the square.
 */
void draw_square(screen* _Screen, int _X, int _Y, uint8_t _Color); {
uint8_t tile_size = _Screen->_TileSideLength;
    int start_x = _X * tile_size;
    int start_y = _Y * tile_size;
    uint8_t* buffer = _Screen->_ScreenBuffer;
    uint16_t screen_width = _Screen->_ScreenWidth;

    // Kapslad loop som färgar alla pixlar inom rutan (precis som din gamla draw_block)
    for (uint8_t y = 0; y < tile_size; y++) {
        for (uint8_t x = 0; x < tile_size; x++) {
            buffer[(start_y + y) * screen_width + (start_x + x)] = _Color;
        }
    }
}
/**
 * @brief Draws a square in a cell.
 * @param _Screen A pointer to the screen to draw to.
 * @param _Point The location of the cell.
 * @param _Color The color of the square.
 */
void draw_square_pt(screen* _Screen, point* _Point, uint8_t _Color); {
if (_Point != 0) {
        draw_square(_Screen, _Point->_X, _Point->_Y, _Color);
    }
}
/**
 * @brief Draws a circle in a cell.
 * @param _Screen A pointer to the screen to draw to.
 * @param _X The X coordinate of the cell.
 * @param _Y The Y coordinate of the cell.
 * @param _Color The color of the square.
 */
void draw_circle(screen* _Screen, int _X, int _Y, uint8_t _Color); {
    uint8_t tile_size = _Screen->_TileSideLength;
    int start_x = _X * tile_size;
    int start_y = _Y * tile_size;
    uint8_t* buffer = _Screen->_ScreenBuffer;
    uint16_t screen_width = _Screen->_ScreenWidth;

    int center = tile_size / 2;
    int radius_sq = center * center;

    for (uint8_t y = 0; y < tile_size; y++) {
        for (uint8_t x = 0; x < tile_size; x++) {
            int dx = x - center;
            int dy = y - center;
            int index = (start_y + y) * screen_width + (start_x + x);
            
            // IF pixel is inside cirkle radie -> paint with apple color otherwise black
            if (dx * dx + dy * dy <= radius_sq) {
                buffer[index] = _Color;
            } else {
                buffer[index] = 0x00; 
            }
        }
    }
}

/**
 * @brief Draws a circle in a cell.
 * @param _Screen A pointer to the screen to draw to.
 * @param _Point The location of the cell.
 * @param _Color The color of the square.
 */
void draw_circle_pt(screen* _Screen, point* _Point, uint8_t _Color); {
{
    if (_Point != 0) {
        draw_circle(_Screen, _Point->_X, _Point->_Y, _Color);
    }
}

#endif // !__DRAW_H__
