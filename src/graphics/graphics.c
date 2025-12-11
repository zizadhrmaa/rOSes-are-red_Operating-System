// graphics.c
#include "header/graphics/graphics.h"
#include "header/cpu/portio.h"
#include "header/graphics/font.h"
#include "header/graphics/wallpaper.h"
#include "header/stdlib/string.h"

// Palette (Brightness: 50%)
const uint8_t wallpaper_palette[768] = {
    27,
    20,
    11,
    13,
    19,
    20,
    18,
    19,
    11,
    25,
    19,
    19,
    5,
    12,
    18,
    10,
    12,
    19,
    18,
    20,
    25,
    12,
    9,
    3,
    28,
    25,
    12,
    12,
    17,
    24,
    5,
    10,
    13,
    18,
    11,
    18,
    24,
    15,
    6,
    23,
    15,
    18,
    24,
    19,
    7,
    6,
    9,
    3,
    12,
    17,
    11,
    20,
    25,
    18,
    9,
    3,
    4,
    16,
    5,
    17,
    19,
    21,
    20,
    12,
    25,
    17,
    16,
    5,
    10,
    7,
    5,
    15,
    19,
    19,
    7,
    20,
    25,
    27,
    15,
    16,
    6,
    11,
    25,
    14,
    16,
    10,
    4,
    18,
    15,
    23,
    28,
    25,
    19,
    5,
    1,
    3,
    8,
    3,
    11,
    27,
    22,
    28,
    29,
    31,
    27,
    1,
    4,
    5,
    2,
    6,
    6,
    30,
    28,
    28,
    29,
    27,
    27,
    1,
    2,
    5,
    1,
    6,
    8,
    28,
    26,
    27,
    3,
    2,
    8,
    1,
    3,
    3,
    2,
    8,
    6,
    1,
    4,
    3,
    4,
    3,
    9,
    22,
    14,
    18,
    1,
    8,
    9,
    9,
    6,
    17,
    5,
    4,
    10,
    1,
    1,
    6,
    17,
    7,
    11,
    9,
    6,
    14,
    21,
    13,
    17,
    26,
    24,
    25,
    6,
    4,
    12,
    12,
    5,
    10,
    14,
    6,
    10,
    28,
    25,
    25,
    18,
    12,
    17,
    17,
    7,
    11,
    10,
    5,
    9,
    17,
    8,
    12,
    13,
    8,
    13,
    17,
    11,
    16,
    22,
    16,
    20,
    22,
    16,
    19,
    25,
    22,
    24,
    2,
    10,
    6,
    9,
    8,
    16,
    17,
    10,
    14,
    5,
    6,
    9,
    9,
    6,
    10,
    21,
    18,
    21,
    25,
    26,
    26,
    5,
    4,
    6,
    1,
    5,
    8,
    1,
    6,
    3,
    26,
    28,
    28,
    24,
    18,
    21,
    8,
    5,
    14,
    25,
    20,
    22,
    13,
    7,
    12,
    14,
    10,
    17,
    4,
    8,
    9,
    4,
    6,
    6,
    9,
    8,
    13,
    5,
    10,
    9,
    14,
    10,
    14,
    22,
    20,
    22,
    29,
    29,
    30,
    26,
    27,
    28,
    17,
    12,
    6,
    17,
    14,
    8,
    17,
    14,
    17,
    23,
    17,
    20,
    18,
    16,
    9,
    25,
    22,
    22,
    5,
    8,
    6,
    14,
    12,
    6,
    5,
    3,
    6,
    29,
    26,
    14,
    18,
    14,
    20,
    21,
    18,
    24,
    2,
    10,
    8,
    22,
    22,
    8,
    13,
    12,
    14,
    22,
    21,
    12,
    17,
    16,
    18,
    6,
    6,
    13,
    10,
    16,
    13,
    14,
    12,
    17,
    9,
    8,
    10,
    25,
    16,
    8,
    14,
    10,
    6,
    20,
    18,
    10,
    21,
    21,
    12,
    24,
    21,
    24,
    10,
    14,
    12,
    18,
    16,
    21,
    9,
    14,
    11,
    21,
    20,
    9,
    17,
    12,
    14,
    0,
    1,
    2,
    14,
    12,
    8,
    22,
    20,
    24,
    13,
    9,
    16,
    10,
    10,
    13,
    14,
    14,
    17,
    20,
    15,
    20,
    13,
    8,
    10,
    1,
    8,
    3,
    25,
    22,
    10,
    17,
    6,
    18,
    22,
    22,
    24,
    21,
    18,
    18,
    24,
    16,
    18,
    13,
    4,
    14,
    9,
    12,
    10,
    21,
    18,
    6,
    9,
    4,
    7,
    17,
    14,
    6,
    18,
    18,
    10,
    18,
    18,
    21,
    21,
    23,
    17,
    6,
    8,
    13,
    14,
    5,
    16,
    17,
    8,
    11,
    17,
    12,
    20,
    10,
    12,
    13,
    9,
    10,
    6,
    20,
    16,
    9,
    28,
    18,
    10,
    21,
    12,
    15,
    21,
    14,
    6,
    21,
    20,
    7,
    25,
    20,
    9,
    17,
    11,
    6,
    24,
    16,
    7,
    26,
    26,
    19,
    16,
    13,
    9,
    26,
    24,
    28,
    2,
    6,
    13,
    9,
    6,
    6,
    21,
    16,
    6,
    26,
    26,
    20,
    28,
    24,
    13,
    5,
    4,
    2,
    20,
    14,
    8,
    12,
    17,
    13,
    26,
    18,
    9,
    6,
    10,
    13,
    20,
    11,
    14,
    25,
    24,
    18,
    9,
    8,
    6,
    13,
    9,
    5,
    14,
    16,
    17,
    27,
    22,
    22,
    28,
    24,
    27,
    30,
    27,
    16,
    18,
    18,
    18,
    22,
    24,
    25,
    26,
    24,
    13,
    5,
    10,
    17,
    9,
    10,
    9,
    10,
    12,
    17,
    14,
    12,
    20,
    13,
    18,
    24,
    14,
    10,
    9,
    22,
    22,
    22,
    21,
    24,
    28,
    30,
    28,
    16,
    4,
    3,
    3,
    6,
    6,
    2,
    10,
    3,
    13,
    9,
    14,
    17,
    15,
    14,
    6,
    13,
    14,
    14,
    18,
    14,
    14,
    25,
    24,
    21,
    10,
    16,
    17,
    18,
    20,
    22,
    20,
    13,
    5,
    28,
    23,
    24,
    5,
    9,
    16,
    17,
    16,
    6,
    25,
    22,
    27,
    8,
    3,
    6,
    10,
    14,
    21,
    12,
    3,
    14,
    14,
    14,
    9,
    13,
    16,
    21,
    21,
    17,
    24,
    25,
    23,
    11,
    2,
    5,
    12,
    5,
    1,
    5,
    16,
    20,
    26,
    30,
    27,
    27,
    6,
    10,
    6,
    7,
    12,
    10,
    9,
    6,
    2,
    10,
    12,
    6,
    18,
    22,
    28,
    22,
    26,
    29,
    24,
    19,
    24,
    2,
    1,
    8,
    6,
    12,
    17,
    12,
    6,
    6,
    18,
    18,
    7,
    21,
    14,
    13,
    21,
    16,
    14,
    20,
    18,
    12,
    28,
    24,
    22,
    5,
    3,
    12,
    8,
    5,
    16,
    14,
    11,
    20,
    16,
    10,
    10,
    18,
    16,
    24,
    20,
    11,
    16,
    31,
    31,
    31,
    12,
    19,
    31,
    0,
    31,
    0,
    31,
    0,
    0,
    0,
    31,
    31,
    10,
    10,
    10,
    31,
    31,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
};

// -----------------------
// VGA / Palette init
// -----------------------
void initialize_vga()
{
    out(MISC_OUT_REG, 0x63);
    out16(CRT_ADDR_REG, (0x0e << 8) | 0x11);

    out16(CRT_ADDR_REG, (0x5f << 8) | 0x0);
    out16(CRT_ADDR_REG, (0x4f << 8) | 0x1);
    out16(CRT_ADDR_REG, (0x50 << 8) | 0x2);
    out16(CRT_ADDR_REG, (0x82 << 8) | 0x3);
    out16(CRT_ADDR_REG, (0x54 << 8) | 0x4);
    out16(CRT_ADDR_REG, (0x80 << 8) | 0x5);
    out16(CRT_ADDR_REG, (0xbf << 8) | 0x6);
    out16(CRT_ADDR_REG, (0x1f << 8) | 0x7);
    out16(CRT_ADDR_REG, (0x00 << 8) | 0x8);
    out16(CRT_ADDR_REG, (0x41 << 8) | 0x9);
    out16(CRT_ADDR_REG, (0x9c << 8) | 0x10);
    out16(CRT_ADDR_REG, (0x8e << 8) | 0x11);
    out16(CRT_ADDR_REG, (0x8f << 8) | 0x12);
    out16(CRT_ADDR_REG, (0x28 << 8) | 0x13);
    out16(CRT_ADDR_REG, (0x40 << 8) | 0x14);
    out16(CRT_ADDR_REG, (0x96 << 8) | 0x15);
    out16(CRT_ADDR_REG, (0xb9 << 8) | 0x16);
    out16(CRT_ADDR_REG, (0xa3 << 8) | 0x17);

    out16(MEM_MODE_REG, (0x01 << 8) | 0x01);
    out16(MEM_MODE_REG, (0x0f << 8) | 0x02);
    out16(MEM_MODE_REG, (0x00 << 8) | 0x03);
    out16(MEM_MODE_REG, (0x0e << 8) | 0x04);

    out16(GRAP_ADDR_REG, (0x40 << 8) | 0x05);
    out16(GRAP_ADDR_REG, (0x05 << 8) | 0x06);

    in(INPUT_STATUS_1);
    out(ATTR_ADDR_REG, 0x10);
    out16(ATTR_ADDR_REG, 0x41);

    in(INPUT_STATUS_1);
    out(ATTR_ADDR_REG, 0x11);
    out16(ATTR_ADDR_REG, 0x00);

    in(INPUT_STATUS_1);
    out(ATTR_ADDR_REG, 0x12);
    out16(ATTR_ADDR_REG, 0x0f);

    in(INPUT_STATUS_1);
    out(ATTR_ADDR_REG, 0x13);
    out16(ATTR_ADDR_REG, 0x00);

    in(INPUT_STATUS_1);
    out(ATTR_ADDR_REG, 0x14);
    out16(ATTR_ADDR_REG, 0x00);

    out(DAC_WRITE_REG, 0);
    for (int i = 0; i < 768; ++i)
    {
        out(DAC_DATA_REG, wallpaper_palette[i]);
    }

    out(ATTR_ADDR_REG, 0x20);
}

// -----------------------
// Buffers and state
// -----------------------
static uint8_t backBuffer[SCREEN_WIDTH * SCREEN_HEIGHT];

// character-cell buffers
static char screenChar[SCREEN_HEIGHT / BLOCK_HEIGHT][SCREEN_WIDTH / BLOCK_WIDTH];
static uint8_t screenColor[SCREEN_HEIGHT / BLOCK_HEIGHT][SCREEN_WIDTH / BLOCK_WIDTH];

static uint8_t colLimit = SCREEN_WIDTH / BLOCK_WIDTH;
static uint8_t rowLimit = SCREEN_HEIGHT / BLOCK_HEIGHT;
static uint8_t rowDisplayLimit = (SCREEN_HEIGHT / BLOCK_HEIGHT) - 1;

static uint8_t graphics_cursor_row = 0;
static uint8_t graphics_cursor_col = 0;

// -----------------------
// Low-level buffer ops
// -----------------------
void clear_memory_graphics()
{
    // copy wallpaper as initial visible framebuffer
    memcpy(MEMORY_GRAPHICS, wallpaper, sizeof(backBuffer));
}

void clear_back_buffer()
{
    // copy wallpaper to back buffer so everything starts with wallpaper pixels
    memcpy(backBuffer, wallpaper, sizeof(backBuffer));
}

void clear_screen()
{
    // 1. Reset backBuffer & VRAM ke wallpaper
    clear_back_buffer();
    clear_memory_graphics();

    // 2. Clear logical text buffers
    for (uint8_t y = 0; y < rowLimit; y++)
    {
        for (uint8_t x = 0; x < colLimit; x++)
        {
            screenChar[y][x] = 0;
            screenColor[y][x] = DEFAULT_COLOR_BG;
        }
    }

    // 3. Reset cursor position
    graphics_cursor_row = 0;
    graphics_cursor_col = 0;

    // 4. Draw cursor & swap
    draw_cursor();
    swap_buffer();
}

void swap_buffer()
{
    // copy backBuffer into video memory
    memcpy(MEMORY_GRAPHICS, backBuffer, sizeof(backBuffer));
}

void graphics_set_pixel(uint16_t x, uint16_t y, uint8_t color)
{
    if (x >= SCREEN_WIDTH || y >= SCREEN_HEIGHT)
        return;
    backBuffer[y * SCREEN_WIDTH + x] = color;
}

void graphics_set_block(uint8_t x, uint8_t y, uint8_t color)
{
    if (x >= colLimit || y >= rowLimit)
        return;

    uint16_t startX = x * BLOCK_WIDTH;
    uint16_t startY = y * BLOCK_HEIGHT;
    for (uint8_t dx = 0; dx < BLOCK_WIDTH; ++dx)
    {
        for (uint8_t dy = 0; dy < BLOCK_HEIGHT; ++dy)
        {
            graphics_set_pixel(startX + dx, startY + dy, color);
        }
    }
}

// -----------------------
// Cursor
// -----------------------
void graphics_set_cursor(uint8_t x, uint8_t y)
{
    if (x >= colLimit || y >= rowLimit)
        return;
    graphics_cursor_col = x;
    graphics_cursor_row = y;
}

void draw_cursor()
{
    uint16_t startX = graphics_cursor_col * BLOCK_WIDTH;
    uint16_t startY = graphics_cursor_row * BLOCK_HEIGHT;
    for (uint8_t dy = 0; dy < BLOCK_HEIGHT; ++dy)
    {
        graphics_set_pixel(startX, startY + dy, CURSOR_COLOR);
    }
}

void erase_cursor()
{
    uint16_t startX = graphics_cursor_col * BLOCK_WIDTH;
    uint16_t startY = graphics_cursor_row * BLOCK_HEIGHT;
    for (uint8_t dy = 0; dy < BLOCK_HEIGHT; ++dy)
    {
        // restore pixel from wallpaper
        graphics_set_pixel(startX, startY + dy, wallpaper[(startY + dy) * SCREEN_WIDTH + startX]);
    }
}

// -----------------------
// Character rendering
// -----------------------
void graphics_write_char(uint8_t x, uint8_t y, char c, uint8_t color)
{
    if (x >= colLimit || y >= rowLimit)
        return;

    uint8_t index = (uint8_t)c;
    uint16_t blockStartX = x * BLOCK_WIDTH;
    uint16_t blockStartY = y * BLOCK_HEIGHT;

    // store in cell buffers
    screenChar[y][x] = c;
    screenColor[y][x] = color;

    // first copy background (from wallpaper) for that block into backBuffer
    for (uint8_t dx = 0; dx < BLOCK_WIDTH; ++dx)
    {
        for (uint8_t dy = 0; dy < BLOCK_HEIGHT; ++dy)
        {
            uint16_t px = blockStartX + dx;
            uint16_t py = blockStartY + dy;
            graphics_set_pixel(px, py, wallpaper[py * SCREEN_WIDTH + px]);
        }
    }

    // draw glyph pixels using lookup table; lookup[index][0] contains count
    for (int i = 1; i < lookup[index][0]; ++i)
    {
        uint8_t px = lookup[index][i] >> 4;
        uint8_t py = lookup[index][i] & 0x0F;
        graphics_set_pixel(blockStartX + px, blockStartY + py, color);
    }
}

void graphics_write_char_default(uint8_t x, uint8_t y, char c)
{
    graphics_write_char(x, y, c, DEFAULT_COLOR_FG);
}

void graphics_write_string(uint8_t x, uint8_t y, const char *str, uint8_t color)
{
    if (x >= colLimit || y >= rowLimit)
        return;

    uint8_t cx = x;
    uint8_t cy = y;
    const char *p = str;

    while (*p)
    {
        if (*p == '\n')
        {
            cx = 0;
            cy++;
            if (cy >= rowLimit)
                break;
        }
        else
        {
            graphics_write_char(cx, cy, *p, color);
            cx++;
            if (cx >= colLimit)
            {
                cx = 0;
                cy++;
                if (cy >= rowLimit)
                    break;
            }
        }
        ++p;
    }
    swap_buffer();
}

void graphics_write_string_default(uint8_t x, uint8_t y, const char *str)
{
    graphics_write_string(x, y, str, DEFAULT_COLOR_FG);
}

// -----------------------
// Terminal-style stream ops
// -----------------------
void graphics_backspace()
{
    // erase cursor, move back, clear block and redraw from wallpaper
    erase_cursor();

    if (graphics_cursor_col > 0)
    {
        graphics_cursor_col--;
    }
    else if (graphics_cursor_row > 0)
    {
        graphics_cursor_row--;
        graphics_cursor_col = colLimit - 1;
    }

    uint16_t startX = graphics_cursor_col * BLOCK_WIDTH;
    uint16_t startY = graphics_cursor_row * BLOCK_HEIGHT;

    // restore wallpaper for that block
    for (uint8_t dx = 0; dx < BLOCK_WIDTH; ++dx)
    {
        for (uint8_t dy = 0; dy < BLOCK_HEIGHT; ++dy)
        {
            uint16_t px = startX + dx;
            uint16_t py = startY + dy;
            graphics_set_pixel(px, py, wallpaper[py * SCREEN_WIDTH + px]);
        }
    }

    // clear char/color buffer
    screenChar[graphics_cursor_row][graphics_cursor_col] = 0;
    screenColor[graphics_cursor_row][graphics_cursor_col] = DEFAULT_COLOR_BG;

    swap_buffer();
}

void graphics_scroll()
{
    // move logical buffers up one row
    for (uint8_t y = 1; y < rowDisplayLimit; ++y)
    {
        for (uint8_t x = 0; x < colLimit; ++x)
        {
            screenChar[y - 1][x] = screenChar[y][x];
            screenColor[y - 1][x] = screenColor[y][x];
        }
    }

    // clear last row
    for (uint8_t x = 0; x < colLimit; ++x)
    {
        screenChar[rowDisplayLimit - 1][x] = 0;
        screenColor[rowDisplayLimit - 1][x] = DEFAULT_COLOR_BG;
    }

    // repaint full backBuffer from wallpaper for visible rows
    for (uint8_t y = 0; y < rowLimit; ++y)
    {
        uint16_t by = y * BLOCK_HEIGHT;
        for (uint8_t x = 0; x < colLimit; ++x)
        {
            uint16_t bx = x * BLOCK_WIDTH;
            for (uint8_t dx = 0; dx < BLOCK_WIDTH; ++dx)
            {
                for (uint8_t dy = 0; dy < BLOCK_HEIGHT; ++dy)
                {
                    uint16_t px = bx + dx;
                    uint16_t py = by + dy;
                    graphics_set_pixel(px, py, wallpaper[py * SCREEN_WIDTH + px]);
                }
            }
        }
    }

    // redraw characters from buffers
    for (uint8_t y = 0; y < rowLimit; ++y)
    {
        for (uint8_t x = 0; x < colLimit; ++x)
        {
            if (screenChar[y][x] != 0)
                graphics_write_char(x, y, screenChar[y][x], screenColor[y][x]);
        }
    }

    // set cursor to last row start
    graphics_cursor_row = rowDisplayLimit - 1;
    graphics_cursor_col = 0;

    swap_buffer();
}

void graphics_putchar(char c, uint8_t color)
{
    // erase old cursor image
    erase_cursor();

    if (c == '\n')
    {
        graphics_cursor_col = 0;
        graphics_cursor_row++;
        if (graphics_cursor_row >= rowDisplayLimit)
            graphics_scroll();
    }
    else if (c == '\r')
    {
        graphics_cursor_col = 0;
    }
    else if (c == '\b')
    {
        graphics_backspace();
        draw_cursor();
        swap_buffer();
        return;
    }
    else if ((uint8_t)c >= 32 && (uint8_t)c <= 126)
    {
        graphics_write_char(graphics_cursor_col, graphics_cursor_row, c, color);
        graphics_cursor_col++;
        if (graphics_cursor_col >= colLimit)
        {
            graphics_cursor_col = 0;
            graphics_cursor_row++;
            if (graphics_cursor_row >= rowDisplayLimit)
                graphics_scroll();
        }
    }

    // draw cursor and present
    draw_cursor();
    swap_buffer();
}

void graphics_puts(const char *str, uint8_t color)
{
    if (str == NULL)
        return;
    const char *p = str;
    while (*p)
    {
        graphics_putchar(*p, color);
        ++p;
    }
}

void graphics_flush()
{
    memcpy(MEMORY_GRAPHICS, backBuffer, sizeof(backBuffer));
}