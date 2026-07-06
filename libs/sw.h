#ifndef __LIBS_SW_H__
#define __LIBS_SW_H__

#define do_div(n, base)                                         \
    ({                                                          \
        unsigned long __res;                                    \
        __res = ((unsigned long)n) % (unsigned)base;            \
        n = ((unsigned long)n) / (unsigned)base;                \
        __res;                                                  \
    })

#endif /* !__LIBS_SW_H__ */
