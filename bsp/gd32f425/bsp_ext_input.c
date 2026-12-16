#include <bsp_ext_input.h>
#include "board_config.h"
#include "tca9535.h"

static tca9535_t s_chips[2];
static rt_bool_t s_ready = RT_FALSE;

rt_err_t bsp_ext_input_init(void)
{
    rt_err_t ret;

    s_ready = RT_FALSE;

    ret = tca9535_init(&s_chips[0], BSP_TCA9535_BUS_NAME, BSP_TCA9535_CHIP0_ADDR);
    if (ret != RT_EOK)
    {
        return ret;
    }
    ret = tca9535_init(&s_chips[1], BSP_TCA9535_BUS_NAME, BSP_TCA9535_CHIP1_ADDR);
    if (ret != RT_EOK)
    {
        return ret;
    }

    ret = tca9535_set_polarity(&s_chips[0], 0x0000U);
    if (ret == RT_EOK)
    {
        ret = tca9535_set_polarity(&s_chips[1], 0x0000U);
    }
    if (ret == RT_EOK)
    {
        ret = tca9535_set_direction(&s_chips[0], 0xFFFFU);
    }
    if (ret == RT_EOK)
    {
        ret = tca9535_set_direction(&s_chips[1], 0xFFFFU);
    }
    if (ret != RT_EOK)
    {
        return ret;
    }

    s_ready = RT_TRUE;
    return RT_EOK;
}

rt_bool_t bsp_ext_input_is_ready(void)
{
    return s_ready;
}

rt_err_t bsp_ext_input_read_chip(rt_uint8_t chip, rt_uint16_t *value)
{
    if ((s_ready != RT_TRUE) || (value == RT_NULL) || (chip > 1U))
    {
        return -RT_EINVAL;
    }
    return tca9535_read_ports(&s_chips[chip], value);
}

rt_err_t bsp_ext_input_read(rt_uint32_t *value)
{
    rt_uint16_t low = 0U;
    rt_uint16_t high = 0U;
    rt_err_t ret;

    if ((s_ready != RT_TRUE) || (value == RT_NULL))
    {
        return -RT_EINVAL;
    }

    ret = tca9535_read_ports(&s_chips[0], &low);
    if (ret != RT_EOK)
    {
        return ret;
    }
    ret = tca9535_read_ports(&s_chips[1], &high);
    if (ret != RT_EOK)
    {
        return ret;
    }

    *value = ((rt_uint32_t)high << 16) | (rt_uint32_t)low;
    return RT_EOK;
}
