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
void draw_square(screen* _Screen, int _X, int _Y, uint8_t _Color);

/**
 * @brief Draws a square in a cell.
 * @param _Screen A pointer to the screen to draw to.
 * @param _Point The location of the cell.
 * @param _Color The color of the square.
 */
void draw_square_pt(screen* _Screen, point* _Point, uint8_t _Color);

/**
 * @brief Draws a circle in a cell.
 * @param _Screen A pointer to the screen to draw to.
 * @param _X The X coordinate of the cell.
 * @param _Y The Y coordinate of the cell.
 * @param _Color The color of the square.
 */
void draw_circle(screen* _Screen, int _X, int _Y, uint8_t _Color);

/**
 * @brief Draws a circle in a cell.
 * @param _Screen A pointer to the screen to draw to.
 * @param _Point The location of the cell.
 * @param _Color The color of the square.
 */
void draw_circle_pt(screen* _Screen, point* _Point, uint8_t _Color);

#endif // !__DRAW_H__
