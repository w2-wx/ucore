#define __ASSEMBLY__
#include <sw.h>

    .macro SAVE_ALL
    ldi     $sp, -(36 * REGBYTES)($sp)

    STORE   $0,  0*REGBYTES($sp)
    STORE   $1,  1*REGBYTES($sp)
    STORE   $2,  2*REGBYTES($sp)
    STORE   $3,  3*REGBYTES($sp)
    STORE   $4,  4*REGBYTES($sp)
    STORE   $5,  5*REGBYTES($sp)
    STORE   $6,  6*REGBYTES($sp)
    STORE   $7,  7*REGBYTES($sp)
    STORE   $8,  8*REGBYTES($sp)
    STORE   $9,  9*REGBYTES($sp)
    STORE   $10, 10*REGBYTES($sp)
    STORE   $11, 11*REGBYTES($sp)
    STORE   $12, 12*REGBYTES($sp)
    STORE   $13, 13*REGBYTES($sp)
    STORE   $14, 14*REGBYTES($sp)
    STORE   $15, 15*REGBYTES($sp)

    /* copy a0/a1/a2 from HMcode frame */
    STORE   $16, 16*REGBYTES($sp)
    STORE   $17, 17*REGBYTES($sp)
    STORE   $18, 18*REGBYTES($sp)
    STORE   $19, 19*REGBYTES($sp)
    STORE   $20, 20*REGBYTES($sp)
    STORE   $21, 21*REGBYTES($sp)
    STORE   $22, 22*REGBYTES($sp)
    STORE   $23, 23*REGBYTES($sp)
    STORE   $24, 24*REGBYTES($sp)
    STORE   $25, 25*REGBYTES($sp)
    STORE   $26, 26*REGBYTES($sp)
    STORE   $27, 27*REGBYTES($sp)
    STORE   $28, 28*REGBYTES($sp)

    /* copy ps/pc/gp/r16/r17/r18 from HMcode frame */
    ldl     $0,  (36*REGBYTES + 0x00)($sp)
    STORE   $0,  30*REGBYTES($sp)
    ldl     $0,  (36*REGBYTES + 0x08)($sp)
    STORE   $0,  31*REGBYTES($sp)
    ldl     $0,  (36*REGBYTES + 0x10)($sp)
    STORE   $0,  32*REGBYTES($sp)
    ldl     $0,  (36*REGBYTES + 0x18)($sp)
    STORE   $0,  33*REGBYTES($sp)
    ldl     $0,  (36*REGBYTES + 0x20)($sp)
    STORE   $0,  34*REGBYTES($sp)
    ldl     $0,  (36*REGBYTES + 0x28)($sp)
    STORE   $0,  35*REGBYTES($sp)
    .endm

    .macro RESTORE_ALL
    LOAD    $1,  1*REGBYTES($sp)
    LOAD    $2,  2*REGBYTES($sp)
    LOAD    $3,  3*REGBYTES($sp)
    LOAD    $4,  4*REGBYTES($sp)
    LOAD    $5,  5*REGBYTES($sp)
    LOAD    $6,  6*REGBYTES($sp)
    LOAD    $7,  7*REGBYTES($sp)
    LOAD    $8,  8*REGBYTES($sp)
    LOAD    $9,  9*REGBYTES($sp)
    LOAD    $10, 10*REGBYTES($sp)
    LOAD    $11, 11*REGBYTES($sp)
    LOAD    $12, 12*REGBYTES($sp)
    LOAD    $13, 13*REGBYTES($sp)
    LOAD    $14, 14*REGBYTES($sp)
    LOAD    $15, 15*REGBYTES($sp)
    LOAD    $19, 19*REGBYTES($sp)
    LOAD    $20, 20*REGBYTES($sp)
    LOAD    $21, 21*REGBYTES($sp)
    LOAD    $22, 22*REGBYTES($sp)
    LOAD    $23, 23*REGBYTES($sp)
    LOAD    $24, 24*REGBYTES($sp)
    LOAD    $25, 25*REGBYTES($sp)
    LOAD    $26, 26*REGBYTES($sp)
    LOAD    $27, 27*REGBYTES($sp)
    LOAD    $28, 28*REGBYTES($sp)
    LOAD    $0,  0*REGBYTES($sp)
        ldi     $30, 36*REGBYTES($30)
    .endm
    .globl entInt
    .align 4
    .ent entInt
entInt:
    SAVE_ALL
    ldi     $16, 0($31)
    STORE   $16, 29*REGBYTES($sp)
    ldi     $26, __trapret
    mov     $sp, $16
    call    $31, trap
    .end entInt

    .globl entIF
    .align 4
    .ent entIF
entIF:
    SAVE_ALL
    ldi     $16, 3($31)
    STORE   $16, 29*REGBYTES($sp)
    ldi     $26, __trapret
    mov     $sp, $16
    call    $31, trap
    .end entIF

    .globl __trapret
__trapret:
    RESTORE_ALL
    sys_call HMC_rti

