#include "shell.h"

void kernel_main(void)
{
    shell_init();

    shell_run();

    /* shell_run() should never return */
    while (1)
    {
        __asm__ volatile ("hlt");
    }
}
