#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "header/text/framebuffer.h"
#include "header/stdlib/string.h"
#include "header/cpu/portio.h"

void framebuffer_set_cursor(uint8_t r, uint8_t c)
{
    uint16_t pos = c * 80 + r;

    out(CURSOR_PORT_CMD, 0x0F);
    out(CURSOR_PORT_DATA, (uint8_t)(pos & 0xFF));
    out(CURSOR_PORT_CMD, 0x0E);
    out(CURSOR_PORT_DATA, (uint8_t)((pos >> 8) & 0xFF));
}

void framebuffer_write(uint8_t row, uint8_t col, char c, uint8_t fg, uint8_t bg)
{
    uint16_t pos = (row * 80 + col) * 2;
    uint8_t color = (bg << 4) | (fg & 0x0F);

    FRAMEBUFFER_MEMORY_OFFSET[pos] = c;
    FRAMEBUFFER_MEMORY_OFFSET[pos + 1] = color;
}

void framebuffer_clear(void)
{
    size_t total_bytes = 80 * 25 * 2;

    memset(FRAMEBUFFER_MEMORY_OFFSET, 0x00, total_bytes);

    // for (size_t i = 1; i < total_bytes; i++)
    // {
    //     FRAMEBUFFER_MEMORY_OFFSET[i] = 0x07;
    // }
}
