#include "header/cmos/cmos.h"
#include "header/stdlib/string.h"

void syscall(uint32_t eax, uint32_t ebx, uint32_t ecx, uint32_t edx)
{
    __asm__ volatile("mov %0, %%ebx" : : "r"(ebx));
    __asm__ volatile("mov %0, %%ecx" : : "r"(ecx));
    __asm__ volatile("mov %0, %%edx" : : "r"(edx));
    __asm__ volatile("mov %0, %%eax" : : "r"(eax));

    __asm__ volatile("int $0x30");
}

cmos_reader syscall_clock()
{
    cmos_reader data;
    syscall(17, (uint32_t)&data, 0, 0);
    return data;
}

int main(void)
{
    while (1)
    {
        cmos_reader data = syscall_clock();
        char buf[64];
        sprintf(buf, "Time: %02d:%02d:%02d\n", data.hour, data.minute, data.second);
        syscall(6, 65 - strlen(buf), 24, (uint32_t)buf);
        // syscall(6, (uint32_t)buf, (uint32_t)strlen(buf), 0);
        // syscall(7, 0, 0, 0); // Activate keyboard state
    }
    return 0;
}