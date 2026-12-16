#include <rtthread.h>
#include <rtdevice.h>
#include <finsh.h>
#include <bsp.h>
#include <bsp_led.h>
#include "app_hw.h"

#define LED_THREAD_STACK_SIZE  1024
#define LED_THREAD_PRIORITY    15
#define LED_BLINK_INTERVAL_MS  500

static void led_thread_entry(void *parameter)
{
    (void)parameter;

    rt_kprintf("[app] board: %s, sysclk: %u Hz\n",
               bsp_get_name(), (unsigned int)bsp_get_system_clock_hz());

    while (1)
    {
        bsp_led_toggle();
        rt_thread_mdelay(LED_BLINK_INTERVAL_MS);
    }
}

int main(void)
{
    rt_thread_t tid;

    (void)app_hw_init();

    tid = rt_thread_create("led", led_thread_entry, RT_NULL,
                           LED_THREAD_STACK_SIZE, LED_THREAD_PRIORITY, 10);
    if (tid != RT_NULL)
    {
        rt_thread_startup(tid);
    }

    return 0;
}

static int led(int argc, char **argv)
{
    (void)argc;
    (void)argv;

    bsp_led_toggle();
    rt_kprintf("[app] led toggled, pin level = %d\n", (int)bsp_led_get());
    return 0;
}
MSH_CMD_EXPORT(led, toggle the status LED);
