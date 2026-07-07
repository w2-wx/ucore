#include <clock.h>
#include <stdio.h>
#include <sw.h>

void clock_init(void)
{
    wrtimer(1);
    ticks = 0;
    cprintf("++ setup timer interrupts\n");
}
