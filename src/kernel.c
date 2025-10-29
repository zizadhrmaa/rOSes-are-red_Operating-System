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
#include "header/filesystem/ext2.h"
#include "header/stdlib/string.h"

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

// static void test_fail_halt(volatile int test_case_id)
// {
//     (void)test_case_id; // Mencegah warning 'unused variable'

//     // Kernel akan berhenti di sini jika ada tes yang gagal.
//     // Periksa nilai 'test_case_id' di debugger Anda.
//     while (1)
//     {
//         // Berhenti
//     }
// }

/**
 * @brief Implementasi minimalis dari strlen.
 */
// static size_t my_strlen(const char *s)
// {
//     size_t len = 0;
//     while (s[len])
//     {
//         len++;
//     }
//     return len;
// }

// /**
//  * @brief Implementasi minimalis dari strcmp.
//  * @return 0 jika sama, non-zero jika berbeda.
//  */
// static int my_strcmp(const char *s1, const char *s2)
// {
//     while (*s1 && (*s1 == *s2))
//     {
//         s1++;
//         s2++;
//     }
//     // Di akhir loop, mereka berbeda atau salah satunya adalah null.
//     // Kita bisa gunakan (unsigned char) untuk perbandingan yang benar.
//     return *(const unsigned char *)s1 - *(const unsigned char *)s2;
// }
// static void test_fail_halt(volatile int test_case_id)
// {
//     (void)test_case_id; // Mencegah warning 'unused variable'

//     // Kernel akan berhenti di sini jika ada tes yang gagal.
//     // Periksa nilai 'test_case_id' di debugger Anda.
//     while (1)
//     {
//         // Berhenti
//     }
// }

/**
 * Asumsi:
 * - initialize_filesystem_ext2() sudah ada.
 * - struct EXT2DriverRequest sudah didefinisikan di tempat lain.
 * - write() adalah fungsi yang sudah ada untuk berinteraksi dengan driver.
 * - Inode 1 adalah root (/).
 * - write() mengembalikan 0 jika sukses, dan nilai non-zero jika error.
 * (Ini dibalik dari logika di kode asli Anda, di mana 0
 * menyebabkan 'while(1)'. Saya akan ubah logikanya:
 * - Jika write() mengembalikan 0, itu SUKSES.
 * - Jika write() mengembalikan non-0, itu ERROR.
 * Jika di sistem Anda 0 = error, silakan ubah 'if (result != 0)' menjadi 'if (result == 0)'.
 * Saya akan mengikuti logika kode asli Anda: 0 = SUKSES (masuk while(1)), non-0 = ERROR (return).
 */

void kernel_setup(void)
{
    initialize_filesystem_ext2();
    struct EXT2DriverRequest req;
    int8_t result;

    char dir_to_delete[] = "aduh";

    // --- Siapkan request untuk menghapus "folder2" ---
    req.parent_inode = 1; // Inode 1 adalah root (/)
    req.name = dir_to_delete;
    req.name_len = 4;        // strlen("folder2")
    req.is_directory = true; // Menandakan kita menghapus sebuah direktori

    // Field lain mungkin tidak relevan untuk 'remove',
    // tapi kita set ke nilai default.
    req.buffer_size = 0;
    req.buf = NULL;

    // Panggil fungsi 'remove'.
    // Ganti ini menjadi 'write(&req)' jika driver Anda menggunakannya
    // untuk operasi penghapusan.
    result = delete(req);

    if (result == 0)
    {
        // Sukses menghapus, loop selamanya (mengikuti logika kode asli)
        while (1)
            ;
    }
    else
    {
        // Gagal menghapus (misal: folder tidak ada), kembali.
        return;
    }
}