#include <intr.h>
#include <sw.h>

void intr_enable(void)
{
    local_irq_enable();
}

void intr_disable(void)
{
    local_irq_disable();
}
