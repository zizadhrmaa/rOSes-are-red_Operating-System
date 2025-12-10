#include <stdint.h>
#include "header/stdlib/string.h"
#include "header/cmos/cmos.h"

#define FRAMEBUFFER_WIDTH 80

void syscall(uint32_t eax, uint32_t ebx, uint32_t ecx, uint32_t edx)
{
    __asm__ volatile("mov %0, %%ebx" : : "r"(ebx));
    __asm__ volatile("mov %0, %%ecx" : : "r"(ecx));
    __asm__ volatile("mov %0, %%edx" : : "r"(edx));
    __asm__ volatile("mov %0, %%eax" : : "r"(eax));
    __asm__ volatile("int $0x30");
}

static inline void int_to_str_zero_pad(uint8_t n, char *buf)
{
    buf[0] = (n / 10) + '0';
    buf[1] = (n % 10) + '0';
    buf[2] = 0;
}

int main(void)
{
    cmos_reader t;
    char time_str[9];
    int len, col;

    while (1)
    {
        syscall(17, (uint32_t)&t, 0, 0);

        uint8_t sec = t.second;
        uint8_t min = t.minute;
        uint8_t hour = (t.hour + 7) % 24;

        int_to_str_zero_pad(hour, time_str);
        time_str[2] = ':';
        int_to_str_zero_pad(min, time_str + 3);
        time_str[5] = ':';
        int_to_str_zero_pad(sec, time_str + 6);

        len = 8;
        col = FRAMEBUFFER_WIDTH - len;

        syscall(22, 24, col, (uint32_t)time_str);

        for (volatile int i = 0; i < 2000000; i++)
            __asm__ volatile("pause");
    }

    return 0;
}