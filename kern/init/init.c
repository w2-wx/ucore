#include <clock.h>
#include <defs.h>
#include <intr.h>
#include <kdebug.h>
#include <stdio.h>
#include <string.h>
#include <sw.h>
#include <trap.h>

int kern_init(void) __attribute__((noreturn));

int kern_init(void)
{
    extern char edata[], end[];
    memset(edata, 0, end - edata);

    const char *message = "(THU.CST) os is loading ...\n";
    cprintf("%s\n\n", message);

    print_kerninfo();

    trap_init();

    clock_init();

    intr_enable();

//    asm volatile("sys_call 0x80"::);
//    asm volatile(".long 0x7a000000"::);

    while (1)
        ;
}
