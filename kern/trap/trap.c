#include <clock.h>
#include <defs.h>
#include <intr.h>
#include <stdio.h>
#include <sw.h>
#include <trap.h>

#define TICK_NUM 100

volatile size_t ticks;

static void print_ticks(void)
{
    cprintf("%d ticks\n", TICK_NUM);
}

void trap_init(void)
{
    extern char entInt[], entIF[];
    register unsigned long gptr __asm__("$29");
    wrkgp(gptr);
    wrent(entInt, 0);
    wrent(entIF, 3);
}
void do_entInt(struct trapframe *tf)
{
    switch (tf->gpr.a0) {
    case 9:     /* OSF_A0_INT__CLK = clock interrupt */
        ticks++;
        if (ticks % TICK_NUM == 0)
            print_ticks();
        wrtimer(1);   /* re-arm timer (oneshot mode) */
        break;
    default:
        cprintf("unknown interrupt a0 = %#lx\n", tf->gpr.a0);
        break;
    }
}
void do_entIF(struct trapframe *tf)
{
    switch (tf->gpr.a0) {
    case 0:     /* breakpoint (sys_call 0x80) */
        cprintf("breakpoint pc = %#lx\n", tf->gpr.pc - 4);
        break;
    case 4:     /* opDEC (illegal instruction) */
        cprintf("opDEC pc = %#lx\n", tf->gpr.pc - 4);
        break;
    default:
        print_trapframe(tf);
        break;
    }
}
void trap(struct trapframe *tf)
{
    if (tf->gpr.cause == 0)
        do_entInt(tf);
    else
        do_entIF(tf);
}
void print_trapframe(struct trapframe *tf)
{
    cprintf("trapframe at %p\n", tf);
    print_regs(&tf->gpr);
}

void print_regs(struct pushregs *gpr)
{
    cprintf("  r0     0x%016lx  r1     0x%016lx\n", gpr->r0,  gpr->r1);
    cprintf("  r2     0x%016lx  r3     0x%016lx\n", gpr->r2,  gpr->r3);
    cprintf("  r4     0x%016lx  r5     0x%016lx\n", gpr->r4,  gpr->r5);
    cprintf("  r6     0x%016lx  r7     0x%016lx\n", gpr->r6,  gpr->r7);
    cprintf("  r8     0x%016lx  r9     0x%016lx\n", gpr->r8,  gpr->r9);
    cprintf("  r10    0x%016lx  r11    0x%016lx\n", gpr->r10, gpr->r11);
    cprintf("  r12    0x%016lx  r13    0x%016lx\n", gpr->r12, gpr->r13);
    cprintf("  r14    0x%016lx  r15    0x%016lx\n", gpr->r14, gpr->r15);
    cprintf("  a0     0x%016lx  a1     0x%016lx\n", gpr->a0,  gpr->a1);
    cprintf("  a2     0x%016lx  r19    0x%016lx\n", gpr->a2,  gpr->r19);
    cprintf("  r20    0x%016lx  r21    0x%016lx\n", gpr->r20, gpr->r21);
    cprintf("  r22    0x%016lx  r23    0x%016lx\n", gpr->r22, gpr->r23);
    cprintf("  r24    0x%016lx  r25    0x%016lx\n", gpr->r24, gpr->r25);
    cprintf("  r26    0x%016lx  r27    0x%016lx\n", gpr->r26, gpr->r27);
    cprintf("  r28    0x%016lx\n", gpr->r28);
    cprintf("  cause  0x%016lx  ps     0x%016lx\n", gpr->cause, gpr->ps);
    cprintf("  pc     0x%016lx  gp     0x%016lx\n", gpr->pc,   gpr->gp);
    cprintf("  r16    0x%016lx  r17    0x%016lx\n", gpr->r16,  gpr->r17);
    cprintf("  r18    0x%016lx\n", gpr->r18);
}
