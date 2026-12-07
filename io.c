#ifndef __IO_H__
#define __IO_H__

#include <stdbool.h>
#include <stdint.h>

/**
 * @brief Represents the D-pad buttons.
 */
enum button {
    NONE            = 0,
    BUTTON_LEFT     = 1 << 0,
    BUTTON_RIGHT    = 1 << 1,
    BUTTON_UP       = 1 << 2,
    BUTTON_DOWN     = 1 << 3
};

/* With both of these functions, you can essentially accomplish the same thing.
 * The reason why both exist is because they provide for a bit of a different
   way of implementing the behavior. Pick whichever you like better!
 */

/**
 * @brief Checks whether a button is pressed.
 * @param _Button The button to check.
 * @return true if the provided button is down, otherwise false.
 */
bool is_button_down(button _Button);

/**
 * @brief Gets the state of all buttons.
 * @return A bitmask representing which buttons were pressed at the time of calling.
 */
button get_button_states();

/**
 * @brief Displays the number on the 7-segment display.
 * @param _Number The number to display.
 */
void display_number(uint16_t _Number);

#endif // !__IO_H__
