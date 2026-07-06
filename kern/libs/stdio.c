#include <defs.h>
#include <stdio.h>

#define KERNEL_PRINTK_BUFF_BASE 0xffffffff80700000UL

static unsigned long printk_offset = 0;

static void cputch(int c, int *cnt) {
    char *buf = (char *)(KERNEL_PRINTK_BUFF_BASE + printk_offset);
    *buf = (char)c;
    printk_offset++;
    (*cnt)++;
}

int vcprintf(const char *fmt, va_list ap) {
    int cnt = 0;
    vprintfmt((void *)cputch, &cnt, fmt, ap);
    return cnt;
}

int cprintf(const char *fmt, ...) {
    va_list ap;
    int cnt;
    va_start(ap, fmt);
    cnt = vcprintf(fmt, ap);
    va_end(ap);
    return cnt;
}

void cputchar(int c) {
    int cnt = 0;
    cputch(c, &cnt);
}

int cputs(const char *str) {
    int cnt = 0;
    char c;
    while ((c = *str++) != '\0') {
        cputch(c, &cnt);
    }
    cputch('\n', &cnt);
    return cnt;
}

int getchar(void) {
    return 0;
}
