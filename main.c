#include "vga.h"
#include "draw.h"
#include "io.h"
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

#define SNAKE_COLOR COLOR(0, 7, 0)   //Green
#define APPLE_COLOR COLOR(7, 0, 0)   //Red

#define MAX_SNAKE_LEN (32 * 24)

//delay function
void delay(int ms) {
    for (int i = 0; i < ms * 1000; i++) {
        volatile int temp = i;
        (void)temp;
    }
}

int main(void) {
    // Initialize screen and associated data.
    screen scr = {};
    memset(&scr, 0, sizeof(scr));

    // Set the tile side length to 10.
    scr._TileSideLength = 10;

    // Initialize VGA, all fields of screen are now valid.
    vga_init(&scr);
// Outer loop to restart game when game over
    while (1) {
        point snake[MAX_SNAKE_LEN];
        int snake_len = 2;         
        int dir_x = 1;             
        int dir_y = 0;
        int score = 0;

        set_leds(0x00);
        //sets 7 segment to 0
        display_number(0);
        // Place snake
        for (int i = 0; i < snake_len; i++) {
            snake[i]._X = (scr._LogicalWidth / 2) - i;
            snake[i]._Y = scr._LogicalHeight / 2;
        }

        // First apple
        point apple = { 10, 10 };
    // Main game loop:
    while (1) {
        // Clears the screen to have a blank slate to draw on!
        vga_cls(&scr);

        // Reads buttons from io.h
            button btn = get_button_states();
            if ((btn & BUTTON_UP) && dir_y == 0) {       
                dir_x = 0; dir_y = -1; 
            } else if ((btn & BUTTON_DOWN) && dir_y == 0) { 
                dir_x = 0; dir_y = 1;  
            } else if ((btn & BUTTON_LEFT) && dir_x == 0) { 
                dir_x = -1; dir_y = 0; 
            } else if ((btn & BUTTON_RIGHT) && dir_x == 0) { 
                dir_x = 1; dir_y = 0;  
            }

            // New head
            point new_head = { snake[0]._X + dir_x, snake[0]._Y + dir_y };

            // Wall collision -> Game Over
            if (new_head._X < 0 || new_head._X >= scr._LogicalWidth || 
                new_head._Y < 0 || new_head._Y >= scr._LogicalHeight) {
                set_leds(0x3FF); 
                delay(2000);
                break; // Jumps out of loop to while(1) to restart game
            }

            // Collision with self -> Game Over
            int collision = 0;
            for (int i = 0; i < snake_len; i++) {
                if (new_head._X == snake[i]._X && new_head._Y == snake[i]._Y) {
                    collision = 1;
                    break;
                }
            }
            if (collision) {
                set_leds(0x3FF);
                delay(2000);
                break;
            }

            // Eat apple 
            if (new_head._X == apple._X && new_head._Y == apple._Y) {
                score++;
                set_leds(score); 
                display_number(score); //score on 7 segment
                snake_len++;
                snake_len++;     
                
                // Randomize the apple
                apple._X = (score * 7) % scr._LogicalWidth;
                apple._Y = (score * 13) % scr._LogicalHeight;
            } else {
               // move snake
                for (int i = snake_len - 1; i > 0; i--) {
                    snake[i] = snake[i - 1];
                }
            }

            snake[0] = new_head;

        // ---- DRAW HERE ----

        // Put any drawing to the screen between cls and swap!
        // You can work between these two very clearly marked comments
        // and I will be happy!

        // Example:
        // draw_square(&scr, 0, 0, COLOR(7, 0, 0)); // Draws a red square at the top left corner.
        for (int i = 0; i < snake_len; i++) {
                draw_square(&scr, snake[i]._X, snake[i]._Y, SNAKE_COLOR);
            }
           //draw apple
           draw_circle(&scr, apple._X, apple._Y, APPLE_COLOR);

for (int x = 0; x < scr._LogicalWidth; x++) {
    draw_square(&scr, x, 0, COLOR(7, 0, 0));                    // Top wall
    draw_square(&scr, x, scr._LogicalHeight - 1, COLOR(7, 0, 0)); // Lower wall
for (int y = 0; y < scr._LogicalHeight; y++) {
    draw_square(&scr, 0, y, COLOR(7, 0, 0));                    // Left wall
    draw_square(&scr, scr._LogicalWidth - 1, y, COLOR(7, 0, 0));  // Right wall
}
        // ---- END OF DRAW HERE ----

        // This swap step swaps the active and back buffers,
        // which causes the new frame to display on the screen.
        vga_swap(&scr);

        // Some form of delay should happen here, in order to control frame timing.
    delay(1000);
        }
    }

    return 0;
}
