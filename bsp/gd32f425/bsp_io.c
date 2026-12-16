#include <bsp_io.h>
#include <rtdevice.h>
#include "board.h"

static const rt_base_t s_do_pins[BSP_DO_MAX] =
{
    GET_PIN(BSP_DO01_PORT, BSP_DO01_PIN),
    GET_PIN(BSP_DO02_PORT, BSP_DO02_PIN),
    GET_PIN(BSP_DO03_PORT, BSP_DO03_PIN),
    GET_PIN(BSP_DO04_PORT, BSP_DO04_PIN),
    GET_PIN(BSP_DO05_PORT, BSP_DO05_PIN),
    GET_PIN(BSP_DO06_PORT, BSP_DO06_PIN),
    GET_PIN(BSP_DO07_PORT, BSP_DO07_PIN),
    GET_PIN(BSP_DO08_PORT, BSP_DO08_PIN),
    GET_PIN(BSP_DO09_PORT, BSP_DO09_PIN),
    GET_PIN(BSP_DO10_PORT, BSP_DO10_PIN),
    GET_PIN(BSP_DO11_PORT, BSP_DO11_PIN),
    GET_PIN(BSP_DO12_PORT, BSP_DO12_PIN),
};

static const rt_base_t s_di_pins[BSP_DI_MAX] =
{
    GET_PIN(BSP_DI01_PORT, BSP_DI01_PIN),
    GET_PIN(BSP_DI02_PORT, BSP_DI02_PIN),
    GET_PIN(BSP_DI03_PORT, BSP_DI03_PIN),
    GET_PIN(BSP_DI04_PORT, BSP_DI04_PIN),
    GET_PIN(BSP_DI05_PORT, BSP_DI05_PIN),
    GET_PIN(BSP_DI06_PORT, BSP_DI06_PIN),
};

rt_err_t bsp_io_init(void)
{
    rt_size_t i;

    for (i = 0; i < (rt_size_t)BSP_DO_MAX; i++)
    {
        rt_pin_mode(s_do_pins[i], PIN_MODE_OUTPUT);
        rt_pin_write(s_do_pins[i], PIN_LOW);
    }

    for (i = 0; i < (rt_size_t)BSP_DI_MAX; i++)
    {
        rt_pin_mode(s_di_pins[i], PIN_MODE_INPUT);
    }

    return RT_EOK;
}

void bsp_do_write(bsp_do_t ch, rt_uint8_t level)
{
    if ((rt_uint32_t)ch >= (rt_uint32_t)BSP_DO_MAX)
    {
        return;
    }
    rt_pin_write(s_do_pins[ch], (level != 0U) ? PIN_HIGH : PIN_LOW);
}

rt_uint8_t bsp_do_read(bsp_do_t ch)
{
    if ((rt_uint32_t)ch >= (rt_uint32_t)BSP_DO_MAX)
    {
        return 0U;
    }
    return (rt_pin_read(s_do_pins[ch]) == PIN_HIGH) ? 1U : 0U;
}

rt_uint8_t bsp_di_read(bsp_di_t ch)
{
    if ((rt_uint32_t)ch >= (rt_uint32_t)BSP_DI_MAX)
    {
        return 0U;
    }
    return (rt_pin_read(s_di_pins[ch]) == PIN_HIGH) ? 1U : 0U;
}
