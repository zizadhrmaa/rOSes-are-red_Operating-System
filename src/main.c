/**
 * main.c
 * * Program penguji (Test Harness) untuk driver EXT2 IF2130.
 * * CARA KOMPILASI (Contoh):
 * gcc main.c src/ext2.c src/disk.c src/stdlib/string.c -I ./header -o test_ext2
 * * (Sesuaikan path 'src/...' dengan lokasi file .c Anda)
 * * CARA PENGGUNAAN:
 * 1. Hapus file 'storage.bin' lama Anda (jika ada).
 * 2. Set MODE = 1 di bawah ini.
 * 3. Kompilasi dan jalankan: ./test_ext2
 * 4. Periksa output terminal DAN periksa 'storage.bin' dengan hex editor.
 * 5. (Untuk tes sample) Ganti nama 'sample-image.bin' menjadi 'storage.bin'
 * 6. (Untuk tes sample) Sesuaikan 'fs_signature' di ext2.c agar cocok.
 * 7. Set MODE = 2 di bawah ini.
 * 8. Kompilasi ulang dan jalankan: ./test_ext2
 */

#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

// Header dari proyek Anda
#include "header/disk.h"
#include "header/filesystem/ext2.h"

// --- Buffer Global untuk Tes ---
// Buffer untuk menulis data. 8KB cukup untuk tes indirect block (13 * 512 = 6656 bytes)
uint8_t g_write_buffer[8192];
// Buffer untuk membaca data
uint8_t g_read_buffer[8192];
// Request struct global
struct EXT2DriverRequest req;

/* ================================================================= */
/* =================== FUNGSI HELPER PENGUJIAN ===================== */
/* ================================================================= */

/**
 * @brief Mencetak isi buffer sebagai hex dump.
 * Sangat berguna untuk memverifikasi data mentah.
 */
void print_hex(const char *title, uint8_t *buf, uint32_t size)
{
    printf("--- Hex Dump: %s (Size: %u bytes) ---\n", title, size);
    for (uint32_t i = 0; i < size; i++)
    {
        if (i > 0 && i % 16 == 0)
            printf("\n");
        if (i % 16 == 0)
            printf("%04x: ", i);
        printf("%02x ", buf[i]);
    }
    printf("\n-----------------------------------------\n");
}

/**
 * @brief Membaca buffer direktori dan mencetak entry-nya.
 */
void print_directory(uint8_t *dir_buf)
{
    printf("--- Directory Listing ---\n");
    printf("  Inode | RecLen | NameLen | Type | Name\n");
    printf("-----------------------------------------\n");

    uint32_t offset = 0;
    while (offset < BLOCK_SIZE)
    { // Asumsi 1 block dir untuk tes ini
        struct EXT2DirectoryEntry *entry = get_directory_entry(dir_buf, offset);

        // Jika rec_len 0, berarti ada korupsi/akhir yang aneh
        if (entry->rec_len == 0)
        {
            printf("  [Error] rec_len is 0. Stopping parse.\n");
            break;
        }

        // Jika inode 0, ini adalah entry yang (kemungkinan) dihapus.
        // Kita tetap cetak untuk debugging.
        if (entry->inode == 0)
        {
            printf("  %-5u | %-6u | %-7u | %-4u | [Unused Entry]\n",
                   entry->inode, entry->rec_len, entry->name_len, entry->file_type);
            offset += entry->rec_len;
            continue; // Lanjut ke entry berikutnya
        }

        char *name = get_entry_name(entry);
        printf("  %-5u | %-6u | %-7u | %-4u | %.*s\n",
               entry->inode, entry->rec_len, entry->name_len, entry->file_type,
               (int)entry->name_len, name);

        offset += entry->rec_len;
    }
    printf("-----------------------------------------\n");
}

/**
 * @brief Helper untuk mencari inode dari sebuah nama di dalam direktori
 * Menggunakan g_read_buffer sebagai buffer temporary
 */
uint32_t find_inode_in_dir(uint32_t parent_inode, const char *name)
{
    req.parent_inode = parent_inode;
    req.buf = g_read_buffer;
    req.buffer_size = BLOCK_SIZE;
    int8_t ret = read_directory(&req);
    if (ret != 0)
        return 0; // Gagal baca parent

    uint32_t offset = 0;
    while (offset < BLOCK_SIZE)
    {
        struct EXT2DirectoryEntry *entry = get_directory_entry(g_read_buffer, offset);
        if (entry->rec_len == 0)
            break;
        if (entry->inode != 0)
        {
            char *entry_name = get_entry_name(entry);
            if (entry->name_len == strlen(name) && strncmp(entry_name, name, entry->name_len) == 0)
            {
                return entry->inode;
            }
        }
        offset += entry->rec_len;
    }
    return 0; // Tidak ketemu
}

/* ================================================================= */
/* ===================== SKENARIO TES CRUD ========================= */
/* ================================================================= */

/**
 * @brief Tes 1: Verifikasi inisialisasi dan isi root directory
 * Ini adalah tes pertama yang baik setelah create_ext2()
 */
void test_read_root()
{
    printf("\n[Test 1] Membaca Root Directory (Inode 2)...\n");
    req.parent_inode = 2; // Root
    req.buf = g_read_buffer;
    req.buffer_size = BLOCK_SIZE; // Asumsi root dir 1 block

    int8_t ret = read_directory(&req);
    if (ret == 0)
    {
        printf("  [SUCCESS] read_directory(root) berhasil.\n");
        print_directory(g_read_buffer);
        // Verifikasi: Harusnya Anda lihat '.' (inode 2) dan '..' (inode 2)
    }
    else
    {
        printf("  [FAILED] read_directory(root) gagal dengan kode %d\n", ret);
    }
}

/**
 * @brief Tes 2: Menulis file kecil, lalu membacanya kembali
 */
void test_write_read_small_file()
{
    printf("\n[Test 2] Menulis & Membaca File Kecil ('hello.txt')...\n");
    const char *filename = "hello.txt";
    const char *content = "Hello EXT2 World from IF2130!";

    // --- WRITE ---
    printf("  Menulis '%s'...\n", filename);
    req.parent_inode = 2; // Tulis di root
    req.name = (char *)filename;
    req.name_len = strlen(filename);
    req.buf = (void *)content;
    req.buffer_size = strlen(content) + 1; // +1 untuk null terminator
    req.is_directory = false;

    int8_t ret = write(&req);
    if (ret != 0)
    {
        printf("  [FAILED] write gagal dengan kode %d\n", ret);
        return;
    }
    printf("  [SUCCESS] write berhasil.\n");

    // --- READ ---
    printf("  Membaca kembali '%s'...\n", filename);
    memset(g_read_buffer, 0, 128); // Bersihkan buffer baca
    req.parent_inode = 2;
    req.name = (char *)filename;
    req.name_len = strlen(filename);
    req.buf = g_read_buffer;
    req.buffer_size = 128; // Buffer lebih dari cukup

    ret = read(req); // read() pass-by-value
    if (ret != 0)
    {
        printf("  [FAILED] read gagal dengan kode %d\n", ret);
        return;
    }
    printf("  [SUCCESS] read berhasil.\n");

    // --- VERIFY ---
    printf("  Data dibaca: '%s'\n", (char *)g_read_buffer);
    if (strcmp((char *)g_read_buffer, content) == 0)
    {
        printf("  [VERIFIED] Data yang dibaca = data yang ditulis.\n");
    }
    else
    {
        printf("  [VERIFY FAILED] Data tidak cocok!\n");
    }

    // Verifikasi juga isi root
    test_read_root();
}

/**
 * @brief Tes 3: Membuat direktori baru, lalu membacanya
 */
void test_create_read_dir()
{
    printf("\n[Test 3] Membuat & Membaca Direktori ('/data')...\n");
    const char *dirname = "data";

    // --- CREATE DIR ---
    printf("  Membuat '/%s'...\n", dirname);
    req.parent_inode = 2;
    req.name = (char *)dirname;
    req.name_len = strlen(dirname);
    req.buf = NULL;
    req.buffer_size = 0; // Signal untuk buat direktori
    req.is_directory = true;

    int8_t ret = write(&req);
    if (ret != 0)
    {
        printf("  [FAILED] write (mkdir) gagal dengan kode %d\n", ret);
        return;
    }
    printf("  [SUCCESS] write (mkdir) berhasil.\n");

    // --- FIND INODE ---
    printf("  Mencari inode untuk '/%s'...\n", dirname);
    uint32_t data_inode = find_inode_in_dir(2, dirname);
    if (data_inode == 0)
    {
        printf("  [FAILED] Direktori '%s' tidak ditemukan di root setelah dibuat!\n", dirname);
        return;
    }
    printf("  Ditemukan '/%s' di inode %u.\n", dirname, data_inode);

    // --- READ NEW DIR ---
    printf("  Membaca isi '/%s'...\n", dirname);
    req.parent_inode = data_inode; // Baca direktori baru
    req.buf = g_read_buffer;
    req.buffer_size = BLOCK_SIZE;

    ret = read_directory(&req);
    if (ret == 0)
    {
        printf("  [SUCCESS] read_directory('/%s') berhasil.\n", dirname);
        print_directory(g_read_buffer);
        // Verifikasi: Harusnya Anda lihat '.' (inode 'data_inode') dan '..' (inode 2)
    }
    else
    {
        printf("  [FAILED] read_directory('/%s') gagal dengan kode %d\n", dirname);
    }
}

/**
 * @brief Tes 4: Menghapus file dan memverifikasi
 */
void test_delete_file()
{
    printf("\n[Test 4] Menghapus File ('hello.txt')...\n");
    const char *filename = "hello.txt";

    // --- DELETE ---
    req.parent_inode = 2;
    req.name = (char *)filename;
    req.name_len = strlen(filename);
    req.is_directory = false;

    int8_t ret = delete(req); // delete() pass-by-value
    if (ret != 0)
    {
        printf("  [FAILED] delete gagal dengan kode %d\n", ret);
        // Mungkin file tidak ada dari tes sebelumnya?
    }
    else
    {
        printf("  [SUCCESS] delete berhasil.\n");
    }

    // --- VERIFY BY READING ---
    printf("  Mencoba membaca file yang sudah dihapus...\n");
    req.parent_inode = 2;
    req.name = (char *)filename;
    req.name_len = strlen(filename);
    req.buf = g_read_buffer;
    req.buffer_size = 128;

    ret = read(req);
    if (ret == 3)
    { // 3 = Not Found (sesuai spek)
        printf("  [VERIFIED] Read gagal dengan kode 3 (Not Found).\n");
    }
    else
    {
        printf("  [VERIFY FAILED] Read seharusnya gagal (kode 3), tapi mengembalikan %d\n", ret);
    }

    // Verifikasi juga isi root
    test_read_root();
}

/**
 * @brief Tes 5: Menghapus direktori (kosong dan tidak kosong)
 */
void test_delete_dir()
{
    printf("\n[Test 5] Menghapus Direktori...\n");

    // --- TEST NON-EMPTY ---
    printf("  Membuat '/data2/file.txt' untuk tes delete non-empty...\n");
    const char *dirname = "data2";
    const char *filename = "file.txt";

    // 1. Buat 'data2'
    req.parent_inode = 2;
    req.name = (char *)dirname;
    req.name_len = strlen(dirname);
    req.buffer_size = 0;
    req.is_directory = true;
    write(&req);

    // 2. Cari inode 'data2'
    uint32_t data2_inode = find_inode_in_dir(2, dirname);
    if (data2_inode == 0)
    {
        printf("  [FAILED] Tidak bisa membuat/menemukan 'data2'. Skip tes non-empty.\n");
    }
    else
    {
        // 3. Buat 'file.txt' di dalam 'data2'
        req.parent_inode = data2_inode; // <-- Parent adalah 'data2'
        req.name = (char *)filename;
        req.name_len = strlen(filename);
        req.buf = "test";
        req.buffer_size = 5;
        req.is_directory = false;
        write(&req);

        // 4. Coba hapus 'data2' (seharusnya gagal)
        printf("  Mencoba menghapus '/%s' (non-empty)...\n", dirname);
        req.parent_inode = 2; // <-- Parent adalah root
        req.name = (char *)dirname;
        req.name_len = strlen(dirname);
        req.is_directory = true;
        int8_t ret = delete(req);

        if (ret == 2)
        { // 2 = Not Empty (sesuai spek)
            printf("  [VERIFIED] Delete gagal dengan kode 2 (Folder not empty).\n");
        }
        else
        {
            printf("  [VERIFY FAILED] Delete seharusnya gagal (kode 2), tapi mengembalikan %d\n", ret);
        }
    }

    // --- TEST EMPTY ---
    printf("  Mencoba menghapus '/data' (empty)...\n");
    req.parent_inode = 2;
    req.name = "data";
    req.name_len = 4;
    req.is_directory = true;

    int8_t ret = delete(req);
    if (ret == 0)
    {
        printf("  [SUCCESS] delete '/data' berhasil.\n");
    }
    else
    {
        printf("  [FAILED] delete '/data' gagal dengan kode %d (Mungkin tidak ada?)\n", ret);
    }

    // Verifikasi isi root
    test_read_root();
}

/* ================================================================= */
/* ===================== SKENARIO TES EDGE CASE ==================== */
/* ================================================================= */

/**
 * @brief Tes 6: Menulis file tepat 1 block (512B) dan 1 block + 1 byte (513B)
 */
void test_block_boundary()
{
    printf("\n[Test 6] Tes Block Boundary...\n");
    // Buat pattern data
    for (int i = 0; i < 513; i++)
        g_write_buffer[i] = i % 256;

    // --- TEST 1: Tepat 1 Block ---
    const char *filename1 = "512.bin";
    printf("  Menulis %s (512 bytes)...\n", filename1);
    req.parent_inode = 2;
    req.name = (char *)filename1;
    req.name_len = strlen(filename1);
    req.buf = g_write_buffer;
    req.buffer_size = 512;
    req.is_directory = false;
    write(&req);

    memset(g_read_buffer, 0, 8192);
    req.parent_inode = 2;
    req.name = (char *)filename1;
    req.name_len = strlen(filename1);
    req.buf = g_read_buffer;
    req.buffer_size = 8192;
    read(req);

    if (memcmp(g_write_buffer, g_read_buffer, 512) == 0)
    {
        printf("  [VERIFIED] Data 512 bytes cocok.\n");
    }
    else
    {
        printf("  [VERIFY FAILED] Data 512 bytes TIDAK cocok.\n");
    }

    // --- TEST 2: 1 Block + 1 Byte ---
    const char *filename2 = "513.bin";
    printf("  Menulis %s (513 bytes)...\n", filename2);
    req.parent_inode = 2;
    req.name = (char *)filename2;
    req.name_len = strlen(filename2);
    req.buf = g_write_buffer;
    req.buffer_size = 513;
    req.is_directory = false;
    write(&req);

    memset(g_read_buffer, 0, 8192);
    req.parent_inode = 2;
    req.name = (char *)filename2;
    req.name_len = strlen(filename2);
    req.buf = g_read_buffer;
    req.buffer_size = 8192;
    read(req);

    if (memcmp(g_write_buffer, g_read_buffer, 513) == 0)
    {
        printf("  [VERIFIED] Data 513 bytes cocok. (Cek hex editor untuk i_blocks=2)\n");
    }
    else
    {
        printf("  [VERIFY FAILED] Data 513 bytes TIDAK cocok.\n");
    }
}

/**
 * @brief Tes 7: Menulis file 13 block untuk menguji Single Indirect Block
 */
void test_indirect_block()
{
    printf("\n[Test 7] Tes Single Indirect Block (13 blocks)...\n");
    uint32_t size = 13 * BLOCK_SIZE; // 13 * 512 = 6656 bytes

    // Buat pattern data
    for (int i = 0; i < size; i++)
        g_write_buffer[i] = (i + 10) % 256;

    const char *filename = "large.bin";
    printf("  Menulis %s (%u bytes)...\n", filename, size);
    req.parent_inode = 2;
    req.name = (char *)filename;
    req.name_len = strlen(filename);
    req.buf = g_write_buffer;
    req.buffer_size = size;
    req.is_directory = false;

    int8_t ret = write(&req);
    if (ret != 0)
    {
        printf("  [FAILED] write large file gagal kode %d\n", ret);
        return;
    }
    printf("  [SUCCESS] write large file berhasil. (Cek hex editor untuk i_block[12])\n");

    // --- READ ---
    printf("  Membaca kembali %s...\n", filename);
    memset(g_read_buffer, 0, 8192);
    req.parent_inode = 2;
    req.name = (char *)filename;
    req.name_len = strlen(filename);
    req.buf = g_read_buffer;
    req.buffer_size = 8192; // Buffer cukup

    ret = read(req);
    if (ret != 0)
    {
        printf("  [FAILED] read large file gagal kode %d\n", ret);
        return;
    }
    printf("  [SUCCESS] read large file berhasil.\n");

    // --- VERIFY ---
    if (memcmp(g_write_buffer, g_read_buffer, size) == 0)
    {
        printf("  [VERIFIED] Data %u bytes cocok.\n", size);
    }
    else
    {
        printf("  [VERIFY FAILED] Data %u bytes TIDAK cocok.\n", size);
        // print_hex("Expected", g_write_buffer, 64);
        // print_hex("Got", g_read_buffer, 64);
    }
}

/* ================================================================= */
/* ======================== FUNGSI MAIN ============================ */
/* ================================================================= */

int main()
{
    /* * PILIH MODE TES:
     * MODE 1: Format disk baru (storage.bin) dan jalankan tes TULIS/HAPUS.
     * (Pastikan 'storage.bin' lama sudah dihapus!)
     * * MODE 2: Baca 'sample-image.bin' (READ-ONLY).
     * (Ganti nama 'sample-image.bin' -> 'storage.bin' dan
     * sesuaikan 'fs_signature' di ext2.c agar cocok!)
     */
    const int MODE = 1;

    printf("========= Memulai EXT2 Filesystem Tester =========\n");
    if (MODE == 1)
    {
        printf("MODE: 1 (Format & Write/Delete Tests)\n");
        printf("Pastikan 'storage.bin' lama sudah dihapus!\n");
    }
    else
    {
        printf("MODE: 2 (Read-Only Test on sample-image.bin)\n");
        printf("Pastikan 'storage.bin' adalah 'sample-image.bin'!\n");
        printf("Pastikan 'fs_signature' di ext2.c sudah disamakan!\n");
    }
    printf("====================================================\n\n");

    // Inisialisasi filesystem
    // Ini akan memanggil create_ext2() jika MODE=1 (storage kosong)
    // atau hanya me-load superblock jika MODE=2 (storage sudah ada)
    initialize_filesystem_ext2();
    printf("[Main] Filesystem diinisialisasi.\n");

    if (MODE == 1)
    {
        // --- Urutan tes untuk MODE 1 ---
        test_read_root();             // Verifikasi format
        test_write_read_small_file(); // Tes R/W dasar
        test_create_read_dir();       // Tes mkdir
        test_delete_file();           // Tes delete file
        test_delete_dir();            // Tes delete dir (empty & non-empty)

        // Tes Edge Case
        test_block_boundary();
        test_indirect_block();

        printf("\n[Main] Tes Tulis/Hapus selesai.\n");
        printf("Sekarang, periksa 'storage.bin' dengan HEX EDITOR!\n");
    }
    else
    {
        // --- Urutan tes untuk MODE 2 ---
        printf("\n[Main] Menjalankan tes Read-Only pada image...\n");
        test_read_root();

        // Coba baca file yang mungkin ada di sample
        printf("\n[Main] Mencoba membaca 'README.txt' (jika ada)...\n");
        req.parent_inode = 2;
        req.name = "README.txt"; // Ganti jika namanya beda
        req.name_len = 10;
        req.buf = g_read_buffer;
        req.buffer_size = 8192;

        int8_t ret = read(req);
        if (ret == 0)
        {
            printf("  [SUCCESS] Berhasil membaca 'README.txt':\n---\n%s\n---\n", (char *)g_read_buffer);
        }
        else
        {
            printf("  [FAILED] Gagal membaca 'README.txt' kode %d (Mungkin tidak ada).\n", ret);
        }
    }

    printf("\n========= Pengujian Selesai =========\n");
    return 0;
}