#include <stdint.h>
#include <stdbool.h>
#include "header/kernel-entrypoint.h"
#include "header/cpu/gdt.h"
#include "header/cpu/portio.h"
#include "header/cpu/idt.h"
#include "header/cpu/interrupt.h"
#include "header/text/framebuffer.h"
#include "header/driver/keyboard.h"
#include "header/driver/disk.h"

// void kernel_setup(void)
// {
//     load_gdt(&_gdt_gdtr);
//     pic_remap();
//     initialize_idt();
//     framebuffer_clear();
//     framebuffer_set_cursor(0, 0);
//     __asm__("int $0x4");
//     while (true)
//         ;
// }

// void kernel_setup(void)
// {
//     load_gdt(&_gdt_gdtr);
//     pic_remap();
//     initialize_idt();
//     activate_keyboard_interrupt();
//     framebuffer_clear();
//     framebuffer_set_cursor(0, 0);

//     int row = 0, col = 0;
//     keyboard_state_activate();
//     while (true)
//     {
//         char c;
//         get_keyboard_buffer(&c);
//         if (c)
//         {
//             if (c == '\n')
//             {
//                 row++;
//                 col = 0;
//             }
//             else if (c == '\b')
//             {
//                 if (col > 0)
//                 {
//                     col--;
//                 }
//                 else if (row > 0)
//                 {
//                     row--;
//                     col = FRAMEBUFFER_WIDTH - 1;
//                 }
//                 framebuffer_write(row, col, ' ', 0x0F, 0);
//             }
//             else if (c == KEY_UP_ARROW)
//             {
//                 if (row > 0)
//                     row--;
//             }
//             else if (c == KEY_RIGHT_ARROW)
//             {
//                 if (col < FRAMEBUFFER_WIDTH - 1)
//                     col++;
//             }
//             else if (c == KEY_DOWN_ARROW)
//             {
//                 if (row < FRAMEBUFFER_HEIGHT - 1)
//                     row++;
//             }
//             else if (c == KEY_LEFT_ARROW)
//             {
//                 if (col > 0)
//                     col--;
//             }
//             else
//             {
//                 framebuffer_write(row, col, c, 0xF, 0);
//                 col++;
//             }
//             if (col >= FRAMEBUFFER_WIDTH)
//             {
//                 col = 0;
//                 row++;
//             }
//             if (row >= FRAMEBUFFER_HEIGHT)
//             {
//                 row = FRAMEBUFFER_HEIGHT - 1;
//             }
//             framebuffer_set_cursor(row, col);
//         }
//     }
// }

void kernel_setup(void)
{
    load_gdt(&_gdt_gdtr);
    pic_remap();
    activate_keyboard_interrupt();
    initialize_idt();
    framebuffer_clear();
    framebuffer_set_cursor(0, 0);

    struct BlockBuffer b;
    for (int i = 0; i < 512; i++)
        b.buf[i] = i % 16;
    write_blocks(&b, 17, 1);
    while (true)
        ;
}
