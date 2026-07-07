#ifndef __KERN_TRAP_TRAP_H__
#define __KERN_TRAP_TRAP_H__

#include <defs.h>

struct pushregs {
    uintptr_t r0;       // $0
    uintptr_t r1;       // $1
    uintptr_t r2;       // $2
    uintptr_t r3;       // $3
    uintptr_t r4;       // $4
    uintptr_t r5;       // $5
    uintptr_t r6;       // $6
    uintptr_t r7;       // $7
    uintptr_t r8;       // $8
    uintptr_t r9;       // $9   (callee-saved)
    uintptr_t r10;      // $10
    uintptr_t r11;      // $11
    uintptr_t r12;      // $12
    uintptr_t r13;      // $13
    uintptr_t r14;      // $14
    uintptr_t r15;      // $15
    uintptr_t a0;       // $16  (from HMcode: interrupt/exception type)
    uintptr_t a1;       // $17  (from HMcode: vector)
    uintptr_t a2;       // $18  (from HMcode: logout ptr)
    uintptr_t r19;      // $19
    uintptr_t r20;      // $20
    uintptr_t r21;      // $21
    uintptr_t r22;      // $22
    uintptr_t r23;      // $23
    uintptr_t r24;      // $24
    uintptr_t r25;      // $25
    uintptr_t r26;      // $26  (ra: return address)
    uintptr_t r27;      // $27  (call temp)
    uintptr_t r28;      // $28
    uintptr_t cause;    // our extra field: 0=int, 3=exception
    uintptr_t ps;       // saved by HMcode: processor status
    uintptr_t pc;       // saved by HMcode: program counter
    uintptr_t gp;       // saved by HMcode: global pointer ($29)
    uintptr_t r16;      // saved by HMcode (copy of a0)
    uintptr_t r17;      // saved by HMcode (copy of a1)
    uintptr_t r18;      // saved by HMcode (copy of a2)
};

struct trapframe {
    struct pushregs gpr;
};

void trap(struct trapframe *tf);
void trap_init(void);
void print_trapframe(struct trapframe *tf);
void print_regs(struct pushregs *gpr);

#endif /* !__KERN_TRAP_TRAP_H__ */
