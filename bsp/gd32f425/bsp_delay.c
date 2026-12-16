#include <board.h>
#include <rtthread.h>
#include <rthw.h>
#include <stdint.h>

#define DWT_DEMCR_ADDR      0xE000EDFCUL
#define DWT_CTRL_ADDR       0xE0001000UL
#define DWT_CYCCNT_ADDR     0xE0001004UL

static rt_uint32_t s_cycles_per_us;

void bsp_delay_init(void)
{
    volatile rt_uint32_t *demcr = (volatile rt_uint32_t *)DWT_DEMCR_ADDR;
    volatile rt_uint32_t *ctrl = (volatile rt_uint32_t *)DWT_CTRL_ADDR;
    volatile rt_uint32_t *cyccnt = (volatile rt_uint32_t *)DWT_CYCCNT_ADDR;

    *demcr |= (1UL << 24);
    *cyccnt = 0U;
    *ctrl |= 1UL;

    s_cycles_per_us = SystemCoreClock / 1000000UL;
    if (s_cycles_per_us == 0U)
    {
        s_cycles_per_us = 1U;
    }
}

void rt_hw_us_delay(rt_uint32_t us)
{
    volatile rt_uint32_t *cyccnt = (volatile rt_uint32_t *)DWT_CYCCNT_ADDR;
    rt_uint32_t ticks;
    rt_uint32_t start;
    rt_uint32_t guard;

    if ((us == 0U) || (s_cycles_per_us == 0U))
    {
        return;
    }

    ticks = us * s_cycles_per_us;
    start = *cyccnt;
    guard = ticks * 8UL + 1000UL;
    while ((rt_uint32_t)(*cyccnt - start) < ticks)
    {
        if (--guard == 0U)
        {
            break;
        }
    }
}
