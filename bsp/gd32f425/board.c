#include <board.h>
#include <rthw.h>
#include <rtthread.h>
#include <bsp.h>
#include <bsp_led.h>

const char *bsp_get_name(void)
{
    return BSP_BOARD_NAME;
}

uint32_t bsp_get_system_clock_hz(void)
{
    return SystemCoreClock;
}

void SysTick_Handler(void)
{
    rt_interrupt_enter();
    rt_tick_increase();
    rt_interrupt_leave();
}

static void SystemClock_Config(void)
{
    SysTick_Config(SystemCoreClock / RT_TICK_PER_SECOND);
    NVIC_SetPriority(SysTick_IRQn, 0);
}

void rt_hw_board_init(void)
{
#ifdef VECT_TAB_RAM
    SCB->VTOR = 0x10000000U;
#else
    SCB->VTOR = 0x08000000U;
#endif

    nvic_priority_group_set(NVIC_PRIGROUP_PRE4_SUB0);
    SystemClock_Config();
    bsp_delay_init();

    rt_system_heap_init((void *)HEAP_BEGIN, (void *)HEAP_END);

#ifdef RT_USING_COMPONENTS_INIT
    rt_components_board_init();
#endif

#if defined(RT_USING_CONSOLE) && defined(RT_USING_DEVICE)
    rt_console_set_device(RT_CONSOLE_DEVICE_NAME);
#endif

    bsp_led_init();
}
