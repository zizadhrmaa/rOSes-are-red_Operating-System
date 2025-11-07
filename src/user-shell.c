#include <stdint.h>
#include "header/stdlib/string.h"
#include "header/filesystem/ext2.h"

#define BLOCK_COUNT 16
#define MAX_PATH_LEN 1024
#define MAX_CMD_LEN (MAX_PATH_LEN * 2 + MAX_ARGS)
#define MAX_ARGS 16

enum SYSCALL_NUMBERS
{
    SYS_READ = 0,   // read(path, buffer, retcode)
    SYS_GET_KB = 4, // get_keyboard_buffer(char* buf)
    SYS_PUTC = 5,   // putc(char, color)
    SYS_PUTS = 6,   // puts(str, color)
    SYS_KBACT = 7,  // activate_keyboard()
    SYS_CLEAR = 10, // framebuffer_clear()
    SYS_LS = 11,    // ls(path, buffer, retcode)
    SYS_STAT = 12,  // stat(path, stat_buf, retcode)
    SYS_MKDIR = 13, // mkdir(path, new_name, retcode)
    SYS_WRITE = 14, // write(path, buffer, size, retcode)
    SYS_RM = 15     // rm(path, retcode)
};

void syscall(uint32_t eax, uint32_t ebx, uint32_t ecx, uint32_t edx)
{
    __asm__ volatile("mov %0, %%ebx" : /* <Empty> */ : "r"(ebx));
    __asm__ volatile("mov %0, %%ecx" : /* <Empty> */ : "r"(ecx));
    __asm__ volatile("mov %0, %%edx" : /* <Empty> */ : "r"(edx));
    __asm__ volatile("mov %0, %%eax" : /* <Empty> */ : "r"(eax));
    // Note : gcc usually use %eax as intermediate register,
    //        so it need to be the last one to mov
    __asm__ volatile("int $0x30");
}

char g_cwd[1024]; // current working directory

int parse_input(char *input_buffer, char *argv[])
{
    int argc = 0;
    char *token = strtok(input_buffer, " ");
    while (token != NULL && argc < MAX_ARGS - 1)
    {
        argv[argc] = token;
        argc++;
        token = strtok(NULL, " ");
    }
    argv[argc] = NULL;
    return argc;
}

void read_line(char *buffer)
{
    char c = 0;
    int index = 0;
    char newline = '\n';
    char backspace = '\b';

    while (index < MAX_CMD_LEN - 1)
    {
        syscall(SYS_GET_KB, (uint32_t)&c, 0, 0);

        if (c == '\n')
        {
            buffer[index] = '\0';
            syscall(SYS_PUTC, (uint32_t)&newline, 0xF, 0);
            return;
        }
        else if (c == '\b')
        {
            if (index > 0)
            {
                index--;
                buffer[index] = '\0';
                syscall(SYS_PUTC, (uint32_t)&backspace, 0xF, 0);
            }
        }
        else if (c != 0)
        {
            buffer[index] = c;
            index++;
            syscall(SYS_PUTC, (uint32_t)&c, 0xF, 0);
        }
    }

    buffer[index] = '\0';
    syscall(SYS_PUTC, (uint32_t)&newline, 0xF, 0);
}

void handle_cd(int argc, char *argv[])
{
    if (argc != 2)
    {
        syscall(SYS_PUTS, (uint32_t)"Penggunaan: cd <direktori>\n", 0xC, 0);
        return;
    }

    char *target = argv[1];
    char new_path[MAX_PATH_LEN];

    if (strcmp(target, "..") == 0)
    {
        if (strcmp(g_cwd, "/") == 0)
            return;

        int i = 0;
        int last_slash = -1;
        while (g_cwd[i] != '\0')
        {
            if (g_cwd[i] == '/')
                last_slash = i;
            i++;
        }

        if (last_slash == 0)
        {
            strcpy(new_path, "/");
        }
        else
        {
            strcpy(new_path, g_cwd);
            new_path[last_slash] = '\0';
        }
    }
    else
    {
        strcpy(new_path, g_cwd);
        if (strcmp(g_cwd, "/") != 0)
        {
            strcat(new_path, "/");
        }
        strcat(new_path, target);
    }

    int32_t retcode = -1;
    syscall(SYS_STAT, (uint32_t)new_path, (uint32_t)&retcode, 0);

    if (retcode == 0)
    {
        strcpy(g_cwd, new_path);
    }
    else
    {
        syscall(SYS_PUTS, (uint32_t)"Direktori tidak ditemukan.\n", 0xC, 0);
    }
}

void handle_cat(int argc, char *argv[])
{
    if (argc != 2)
    {
        syscall(SYS_PUTS, (uint32_t)"Penggunaan: cat <file>\n", 0xC, 0);
        return;
    }

    char file_buffer[4096];
    int32_t retcode = -1;

    char full_path[MAX_PATH_LEN];
    strcpy(full_path, g_cwd);
    if (strcmp(g_cwd, "/") != 0)
        strcat(full_path, "/");
    strcat(full_path, argv[1]);

    syscall(SYS_READ, (uint32_t)full_path, (uint32_t)file_buffer, (uint32_t)&retcode);

    if (retcode == 0)
    {
        syscall(SYS_PUTS, (uint32_t)file_buffer, 0xF, 0);
    }
    else
    {
        syscall(SYS_PUTS, (uint32_t)"File tidak ditemukan.\n", 0xC, 0);
    }
}

int main(void)
{
    char line_buffer[MAX_CMD_LEN];
    char *argv[MAX_ARGS];
    int argc;

    syscall(SYS_KBACT, 0, 0, 0);
    syscall(SYS_CLEAR, 0, 0, 0);

    strcpy(g_cwd, "/");

    while (true)
    {
        syscall(SYS_PUTS, (uint32_t)"rOSes_are_red:", 0x0B, 0);
        syscall(SYS_PUTS, (uint32_t)g_cwd, 0x0B, 0);
        syscall(SYS_PUTS, (uint32_t)"~$ ", 0x0B, 0);

        read_line(line_buffer);

        if (line_buffer[0] == '\0')
        {
            continue;
        }

        argc = parse_input(line_buffer, argv);

        if (strcmp(argv[0], "cd") == 0)
        {
            handle_cd(argc, argv);
        }
        else if (strcmp(argv[0], "ls") == 0)
        {
            char ls_buffer[MAX_CMD_LEN];
            int32_t retcode = -1;
            syscall(SYS_LS, (uint32_t)g_cwd, (uint32_t)ls_buffer, (uint32_t)&retcode);

            if (retcode == 0)
            {
                syscall(SYS_PUTS, (uint32_t)ls_buffer, 0xF, 0);
            }
        }
        else if (strcmp(argv[0], "cat") == 0)
        {
            handle_cat(argc, argv);
        }
        else if (strcmp(argv[0], "mkdir") == 0)
        {
            if (argc != 2)
            {
                syscall(SYS_PUTS, (uint32_t)"Penggunaan: mkdir <nama_dir>\n", 0xC, 0);
            }
            else
            {
                int32_t retcode = -1;
                syscall(SYS_MKDIR, (uint32_t)g_cwd, (uint32_t)argv[1], (uint32_t)&retcode);
                if (retcode != 0)
                {
                    syscall(SYS_PUTS, (uint32_t)"Gagal membuat direktori.\n", 0xC, 0);
                }
            }
        }
        else if (strcmp(argv[0], "cp") == 0)
        {
            if (argc != 3)
            {
                syscall(SYS_PUTS, (uint32_t)"Penggunaan: cp <sumber> <tujuan>\n", 0xC, 0);
            }
            else
            {
                char read_buf[4096];
                int32_t ret_read = -1;
                syscall(SYS_READ, (uint32_t)argv[1], (uint32_t)read_buf, (uint32_t)&ret_read);
                if (ret_read == 0)
                {
                    int32_t ret_write = -1;
                    syscall(SYS_WRITE, (uint32_t)argv[2], (uint32_t)read_buf, (uint32_t)&ret_write);
                    if (ret_write != 0)
                    {
                        syscall(SYS_PUTS, (uint32_t)"Gagal menulis file tujuan.\n", 0xC, 0);
                    }
                }
                else
                {
                    syscall(SYS_PUTS, (uint32_t)"Gagal membaca file sumber.\n", 0xC, 0);
                }
            }
        }
        else if (strcmp(argv[0], "rm") == 0)
        {
            if (argc != 2)
            {
                syscall(SYS_PUTS, (uint32_t)"Penggunaan: rm <file>\n", 0xC, 0);
            }
            else
            {
                int32_t retcode = -1;
                syscall(SYS_RM, (uint32_t)g_cwd, (uint32_t)argv[1], (uint32_t)&retcode);
                if (retcode != 0)
                {
                    syscall(SYS_PUTS, (uint32_t)"Gagal menghapus file.\n", 0xC, 0);
                }
            }
        }
        else if (strcmp(argv[0], "clear") == 0)
        {
            syscall(SYS_CLEAR, 0, 0, 0);
        }
        else
        {
            syscall(SYS_PUTS, (uint32_t)"Perintah tidak dikenal: ", 0xC, 0);
            syscall(SYS_PUTS, (uint32_t)argv[0], 0xC, 0);
            syscall(SYS_PUTC, (uint32_t)'\n', 0xC, 0);
        }
    }

    return 0;
}