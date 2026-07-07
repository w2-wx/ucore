#ifndef __LIBS_SW_H__
#define __LIBS_SW_H__
#define REGBYTES        8
#define STORE           stl
#define LOAD            ldl
#define HMC_halt     0x00
#define HMC_wrent    0x34
#define HMC_swpipl   0x35
#define HMC_wrkgp    0x37
#define HMC_wrtimer  0x3B
#define HMC_rti      0x3F
#ifndef __ASSEMBLY__

#define do_div(n, base)                                         \
    ({                                                          \
        unsigned long __res;                                    \
        __res = ((unsigned long)n) % (unsigned)base;            \
        n = ((unsigned long)n) / (unsigned)base;                \
        __res;                                                  \
    })
static inline void wrent(void *entry, unsigned long which)
{
    register void *__r16 __asm__("$16") = entry;
    register unsigned long __r17 __asm__("$17") = which;
    __asm__ __volatile__(
        "sys_call %2 # wrent"
        : "=r"(__r16), "=r"(__r17)
        : "i"(HMC_wrent), "0"(__r16), "1"(__r17)
        : "$1", "$22", "$23", "$24", "$25");
}
static inline void wrkgp(unsigned long gp)
{
    register unsigned long __r16 __asm__("$16") = gp;
    __asm__ __volatile__(
        "sys_call %1 # wrkgp"
        : "=r"(__r16)
        : "i"(HMC_wrkgp), "0"(__r16)
        : "$1", "$22", "$23", "$24", "$25");
}
static inline void wrtimer(unsigned long delta)
{
    register unsigned long __r16 __asm__("$16") = delta;
    __asm__ __volatile__(
        "sys_call %1 # wrtimer"
        : "=r"(__r16)
        : "i"(HMC_wrtimer), "0"(__r16)
        : "$1", "$22", "$23", "$24", "$25");
}

static inline unsigned long swpipl(unsigned long ipl)
{
    register unsigned long __r0 __asm__("$0");
    register unsigned long __r16 __asm__("$16") = ipl;
    __asm__ __volatile__(
        "sys_call %2 # swpipl"
        : "=r"(__r16), "=r"(__r0)
        : "i"(HMC_swpipl), "0"(__r16)        : "$1", "$22", "$23", "$24", "$25");
    return __r0;
}
#define local_irq_enable()  swpipl(0)
#define local_irq_disable() swpipl(7)
#endif /* !__ASSEMBLY__ */
#endif /* !__LIBS_SW_H__ */
