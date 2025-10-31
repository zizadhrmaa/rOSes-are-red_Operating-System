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

void kernel_setup(void)
{
    initialize_filesystem_ext2();

    // 1. Buat /parent
    struct EXT2DriverRequest request1;
    request1.buf = NULL;
    request1.name = "parent";
    request1.name_len = 6;
    request1.parent_inode = 1; // Di dalam root (inode 1)
    request1.buffer_size = 0;
    request1.is_directory = true;

    // 2. Buat /parent2
    struct EXT2DriverRequest request2;
    request2.buf = NULL;
    request2.name = "parent2";
    request2.name_len = 7;
    request2.parent_inode = 1; // Di dalam root (inode 1)
    request2.buffer_size = 0;
    request2.is_directory = true;

    uint8_t res1 = write(&request1);
    uint8_t res2 = write(&request2);

    if (res1 != 0 || res2 != 0)
    {
        // Error handling
        return;
    }

    // --- MULAI LOGIKA BARU ---

    // 3. Kita perlu inode dari "/parent" untuk menambahkan file ke dalamnya
    struct EXT2Inode root_inode;
    read_inode(1, &root_inode); // Baca inode root (inode 1)

    uint32_t parent_inode_num = find_inode_by_name(&root_inode, "parent", 6);
    if (parent_inode_num == 0)
    {
        // Gagal menemukan /parent yang baru saja kita buat? Error.
        return;
    }

    // 4. Buat file: /parent/file.txt
    char file_content[] = "Ini adalah isi file di dalam folder parent.";
    struct EXT2DriverRequest request_file;
    request_file.buf = file_content;
    request_file.name = "file.txt";
    request_file.name_len = 8;
    request_file.parent_inode = parent_inode_num;    // <-- Penting: inode dari /parent
    request_file.buffer_size = sizeof(file_content); // <-- Penting: ukuran konten
    request_file.is_directory = false;

    uint8_t res3 = write(&request_file);

    // 5. Buat folder: /parent/child_folder
    struct EXT2DriverRequest request_folder;
    request_folder.buf = NULL;
    request_folder.name = "child_folder";
    request_folder.name_len = 12;
    request_folder.parent_inode = parent_inode_num; // <-- Penting: inode dari /parent
    request_folder.buffer_size = 0;
    request_folder.is_directory = true;

    uint8_t res4 = write(&request_folder);

    if (res3 != 0 || res4 != 0)
    {
        // Error handling
        return;
    }

    // 6. Hapus salah satunya: /parent/file.txt
    struct EXT2DriverRequest request_del;
    request_del.name = "file.txt";
    request_del.name_len = 8;
    request_del.parent_inode = parent_inode_num; // <-- Hapus dari /parent
    request_del.is_directory = false;            //

    int8_t res_del = delete(request_del);

    struct EXT2Inode verify_parent;
    read_inode(parent_inode_num, &verify_parent);
    uint32_t check_file = find_inode_by_name(&verify_parent, "file.txt", 8);

    // TODO: Print atau log nilai check_file
    // Jika check_file == 0, berarti BERHASIL dihapus
    // Jika check_file != 0, berarti GAGAL dihapus

    // ✅ VERIFIKASI: Apakah child_folder masih ada?
    uint32_t check_folder = find_inode_by_name(&verify_parent, "child_folder", 12);

    if (check_file + check_folder == 90)
    {
        // Error handling saat delete
        return;
    }

    if (res_del != 0)
    {
        // Error handling saat delete
        return;
    }

    // 7. (Tes Tambahan) Coba hapus /parent (sekarang TIDAK kosong)
    // Ini seharusnya GAGAL dengan return code 2 (Directory Not Empty)
    struct EXT2DriverRequest request_del_nonempty;
    request_del_nonempty.name = "parent";
    request_del_nonempty.name_len = 6;
    request_del_nonempty.parent_inode = 1;    // Hapus "parent" dari root "/"
    request_del_nonempty.is_directory = true; // ✅ TAMBAHKAN INI

    int8_t res_del_fail = delete(request_del_nonempty);
    if (res_del_fail != 2)
    {
        // Jika kodenya BUKAN 2, berarti logika delete Anda salah
        return;
    }

    // 8. (Tes Tambahan) Coba hapus /parent2 (yang MASIH kosong)
    // Ini seharusnya SUKSES (return 0)
    struct EXT2DriverRequest request_del_empty;
    request_del_empty.name = "parent2";
    request_del_empty.name_len = 7;
    request_del_empty.parent_inode = 1;    // Hapus "parent2" dari root "/"
    request_del_empty.is_directory = true; // ✅ TAMBAHKAN INI

    int8_t res_del_ok = delete(request_del_empty);
    if (res_del_ok != 0)
    {
        // Jika gagal, logika delete Anda salah
        return;
    }
}