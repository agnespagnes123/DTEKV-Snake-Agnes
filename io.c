#ifndef __IO_H__
#define __IO_H__

#include <stdbool.h>
#include <stdint.h>
//hardware addresses for dtek-v?????
#define SW_BASE      0x04000010
#define BTN_BASE     0x040000d0
#define DISP_BASE    0x04000050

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
bool is_button_down(button _Button); {
    enum button current_states = get_button_states();
    
    // controls the buttons statr
    return (current_states & _Button) != 0;
}
/**
 * @brief Gets the state of all buttons.
 * @return A bitmask representing which buttons were pressed at the time of calling.
 */
button get_button_states(); {
    // reads buttons??? Might be written for switches should be checked
    volatile uint32_t *sw_ptr = (volatile uint32_t *)SW_BASE;
    uint32_t raw_value = (*sw_ptr) & 0xF; // First four bits for directions
    
    return (enum button)raw_value;
}

/**
 * @brief Displays the number on the 7-segment display.
 * @param _Number The number to display.
 */
void display_number(uint16_t _Number); {
    volatile uint32_t *disp_ptr = (volatile uint32_t *)DISP_BASE;
    *disp_ptr = _Number;
}

#endif // !__IO_H__
