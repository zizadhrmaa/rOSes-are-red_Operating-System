#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "header/text/framebuffer.h"
#include "header/cpu/portio.h"

void framebuffer_set_cursor(uint8_t r, uint8_t c)
{
    uint16_t pos = r * FRAMEBUFFER_WIDTH + c;

    out(CURSOR_PORT_CMD, 0x0F);
    out(CURSOR_PORT_DATA, (uint8_t)(pos & 0xFF));
    out(CURSOR_PORT_CMD, 0x0E);
    out(CURSOR_PORT_DATA, (uint8_t)((pos >> 8) & 0xFF));
}

void framebuffer_write(uint8_t row, uint8_t col, char c, uint8_t fg, uint8_t bg)
{
    uint16_t pos = (row * FRAMEBUFFER_WIDTH + col) * 2;
    uint8_t color = (bg << 4) | (fg & 0x0F);

    FRAMEBUFFER_MEMORY_OFFSET[pos] = c;
    FRAMEBUFFER_MEMORY_OFFSET[pos + 1] = color;
}

void framebuffer_clear(void)
{
    uint8_t fg = 0x7;
    uint8_t bg = 0x0;

    for (uint8_t row = 0; row < FRAMEBUFFER_HEIGHT; row++)
    {
        for (uint8_t col = 0; col < FRAMEBUFFER_WIDTH; col++)
        {
            framebuffer_write(row, col, ' ', fg, bg);
        }
    }
    framebuffer_set_cursor(0, 0);
}
