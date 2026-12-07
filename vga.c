#include "vga.h"

/* All addresses for different VGA stuff. */
#define VGA_CONTROLLER_DMA_BASE 0x04000100
/* Represents the active screen buffer.
 * Can be read from to obtain the address of the
   currently active screen buffer.
 * Can be written to in order to trigger the VGA
   controller to swap the active and back buffers.
 */
#define VGA_ACTIVE_BUFFER       ( VGA_CONTROLLER_DMA_BASE + 0x00 )
/* Represents the back buffer.
 * Can be read from to obtain the address of the
   currently set back buffer.
 * Can be written to in order to set the back buffer.
 * Do not do this, it is unnecessary.
 */
#define VGA_BACK_BUFFER         ( VGA_CONTROLLER_DMA_BASE + 0x04 )
/* Represents the screen resolution.
 * X/Width is represented by bits 0-15.
 * Y/Height is represented by bits 16-31.
 * This register is read only.
 */
#define VGA_RESOLUTION          ( VGA_CONTROLLER_DMA_BASE + 0x08 )
/* Represents the current buffer status.
 * Only really useful checking bit 0, that indicates whether a swap
   is pending or whether one has already happened.
   SET      = Swap pending
   UNSET    = Swap done
 */
#define VGA_STATUS              ( VGA_CONTROLLER_DMA_BASE + 0x0C )

/* The first display buffer. */
#define VGA_DISPLAY_BUFFER_1    0x08000000
/* The second display buffer, which is located 320 * 240
   consecutive bytes after the first one.
 */
#define VGA_DISPLAY_BUFFER_2    ( VGA_DISPLAY_BUFFER_1 + ( 320 * 240 ) )

/* The following two functions are just to showcase 
   how reading and writing to integer addresses looks
   and works. This is because the syntax is confusing.

   If you feel these are not needed, it can very easily
   be changed.
 */

inline uint32_t read_value(uint32_t _Address) {
    /* Syntax explanation:
     * (uint32_t*) = This is a type cast. Because we want to use the address
                     as a pointer, we need to tell the compiler that it should
                     interpret our value as a pointer instead. In our case,
                     we reinterpret _Address from being an integer value, to
                     being a pointer to an integer value.
     * *pointer    = The asterisk preceding the  "pointer", in this case being our
                     newly cast _Address value means to dereference the pointer.
                     What this means is that we are now accessing the contents of
                     the pointer, or in other words the data the pointer actually
                     points to. We can then choose to read the value, or write a value
                     in place of the value pointed to by the pointer. All very confusing.
       */
    return *(uint32_t*)_Address;
}

inline void write_value(uint32_t _Address, uint32_t _Value) {
    /* Syntax explanation:
     * In this case, the syntax itself applies exactly the same,
       but in the previous example we were reading from the pointer.
       This time we are writing to it instead, in which case the
       dereferenced pointer appears on the left hand side of the
       equals sign.
     */
    *(uint32_t*)_Address = _Value;
}

void vga_init(screen* _Screen) {
    //Dimentions, logical based on screen size and sizes of tiles
    _Screen->_LogicalWidth = _Screen->_ScreenWidth / _Screen->_TileSideLength;
    _Screen->_LogicalHeight = _Screen->_ScreenHeight / _Screen->_TileSideLength;
    
    //startbuffer
    _Screen->_ScreenBuffer = (uint8_t*)VGA_DISPLAY_BUFFER_2;

    // configure hardware
    write_value(VGA_ACTIVE_BUFFER, VGA_DISPLAY_BUFFER_1);
    write_value(VGA_BACK_BUFFER, (uint32_t)_Screen->_ScreenBuffer);
}

void vga_cls(screen* _Screen) {
    uint32_t total_pixels = _Screen->_ScreenWidth * _Screen->_ScreenHeight;
    uint8_t* buffer = _Screen->_ScreenBuffer;

    // set all pixels to black to rinse buffert
    for (uint32_t i = 0; i < total_pixels; i++) {
        buffer[i] = 0x00;
    }
}

void vga_swap(screen* _Screen) {
    //Triggers hardware to buffer
    write_value(VGA_ACTIVE_BUFFER, (uint32_t)_Screen->_ScreenBuffer);

    // Changes which buffer is to be used next time
    if (_Screen->_ScreenBuffer == (uint8_t*)VGA_DISPLAY_BUFFER_1) {
        _Screen->_ScreenBuffer = (uint8_t*)VGA_DISPLAY_BUFFER_2;
    } else {
        _Screen->_ScreenBuffer = (uint8_t*)VGA_DISPLAY_BUFFER_1;
    }

    // Uppdate hardwares back buffer address
    write_value(VGA_BACK_BUFFER, (uint32_t)_Screen->_ScreenBuffer);
}

bool _vga_is_active(uint8_t* _ScreenBuffer) {
    uint32_t active = read_value(VGA_ACTIVE_BUFFER);
    return active == (uint32_t)_ScreenBuffer;
}

bool _vga_swap_status() {
    uint32_t status = read_value(VGA_STATUS);
    return (status & 0x1) != 0;
}
