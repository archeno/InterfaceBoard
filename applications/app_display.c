#include "app_display.h"
#include "board.h"
#include "tm1640.h"
#include "seg_panel.h"

#define APP_DISPLAY_DIGITS 12U

static tm1640_t s_chip;
static seg_panel_t s_panel;
static rt_bool_t s_inited = RT_FALSE;

static const seg_panel_cfg_t s_panel_cfg = {
    .digits = APP_DISPLAY_DIGITS,
    .grid_map = {0U, 1U, 2U, 3U, 4U, 5U, 6U, 7U, 8U, 9U, 10U, 11U},
    .seg_map = {0U, 1U, 2U, 3U, 4U, 5U, 6U, 7U},
    .name = "seg12",
};

rt_err_t app_display_init(void)
{
    tm1640_cfg_t cfg;
    rt_err_t ret;

    cfg.din_pin = GET_PIN(BSP_TM1640_DIN_PORT, BSP_TM1640_DIN_PIN);
    cfg.sclk_pin = GET_PIN(BSP_TM1640_SCLK_PORT, BSP_TM1640_SCLK_PIN);
    cfg.brightness = BSP_TM1640_BRIGHTNESS;
    cfg.display_on = RT_TRUE;
    cfg.bus = RT_NULL;

    ret = tm1640_init(&s_chip, &cfg);
    if (ret != RT_EOK)
    {
        return ret;
    }

    ret = seg_panel_init(&s_panel, &s_chip, &s_panel_cfg);
    if (ret != RT_EOK)
    {
        return ret;
    }

    s_inited = RT_TRUE;
    return RT_EOK;
}

rt_err_t app_display_show(const char *text)
{
    rt_err_t ret;

    if ((s_inited != RT_TRUE) || (text == RT_NULL))
    {
        return -RT_EINVAL;
    }

    ret = seg_panel_clear(&s_panel);
    if (ret == RT_EOK)
    {
        ret = seg_panel_put_str(&s_panel, 0U, text, APP_DISPLAY_DIGITS);
    }
    if (ret == RT_EOK)
    {
        ret = seg_panel_flush(&s_panel);
    }
    return ret;
}

rt_err_t app_display_clear(void)
{
    rt_err_t ret;

    if (s_inited != RT_TRUE)
    {
        return -RT_EINVAL;
    }

    ret = seg_panel_clear(&s_panel);
    if (ret == RT_EOK)
    {
        ret = seg_panel_flush(&s_panel);
    }
    return ret;
}

rt_err_t app_display_set_brightness(rt_uint8_t level)
{
    rt_err_t ret;

    if (s_inited != RT_TRUE)
    {
        return -RT_EINVAL;
    }

    ret = tm1640_set_brightness(&s_chip, level);
    if (ret == RT_EOK)
    {
        ret = tm1640_flush(&s_chip);
    }
    return ret;
}

rt_err_t app_display_all_on(rt_bool_t enable)
{
    rt_uint8_t i;
    rt_err_t ret = RT_EOK;

    if (s_inited != RT_TRUE)
    {
        return -RT_EINVAL;
    }

    if (enable != RT_TRUE)
    {
        return app_display_clear();
    }

    for (i = 0U; i < APP_DISPLAY_DIGITS; i++)
    {
        ret = seg_panel_put_code(&s_panel, i, 0xFFU);
        if (ret != RT_EOK)
        {
            break;
        }
    }

    return (ret == RT_EOK) ? seg_panel_flush(&s_panel) : ret;
}
