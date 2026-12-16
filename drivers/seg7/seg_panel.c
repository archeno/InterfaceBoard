/*
 * seg_panel.c - 多位数码管面板抽象层实现
 *
 * Copyright (c) 2024, MIT License
 */
#include <string.h>
#include <rtthread.h>

#include "seg_panel.h"

#define SEG_PANEL_LOCK(p)                                                                                              \
    do                                                                                                                 \
    {                                                                                                                  \
        if ((p)->lock_ready)                                                                                           \
        {                                                                                                              \
            rt_mutex_take(&(p)->lock, RT_WAITING_FOREVER);                                                             \
        }                                                                                                              \
    } while (0)

#define SEG_PANEL_UNLOCK(p)                                                                                            \
    do                                                                                                                 \
    {                                                                                                                  \
        if ((p)->lock_ready)                                                                                           \
        {                                                                                                              \
            rt_mutex_release(&(p)->lock);                                                                              \
        }                                                                                                              \
    } while (0)

/* ================================================================== */
/* 内部：把逻辑段码写入镜像 + 芯片影子寄存器（不含总线时序）             */
/* ================================================================== */
static void seg_panel_commit(seg_panel_t *panel, rt_uint8_t pos, rt_uint8_t code)
{
    if (pos >= panel->cfg.digits)
    {
        return;
    }

    if (panel->shadow[pos] == code)
    {
        return; /* 值没变，不做任何事 */
    }

    panel->shadow[pos] = code;
    tm1640_set_grid(panel->chip, panel->cfg.grid_map[pos], seg7_remap(code, panel->cfg.seg_map));
}

static rt_bool_t seg_panel_field_check(const seg_panel_t *panel, const seg_field_cfg_t *field)
{
    if ((field->width == 0u) || (field->width > SEG_PANEL_MAX_DIGITS))
    {
        return RT_FALSE;
    }
    if (field->decimals >= field->width)
    {
        return RT_FALSE;
    }
    if ((rt_uint16_t)field->pos + (rt_uint16_t)field->width > (rt_uint16_t)panel->cfg.digits)
    {
        return RT_FALSE;
    }
    return RT_TRUE;
}

/* ================================================================== */
/* 初始化 / 反初始化                                                   */
/* ================================================================== */
rt_err_t seg_panel_init(seg_panel_t *panel, tm1640_t *chip, const seg_panel_cfg_t *cfg)
{
    rt_uint8_t i;

    if ((panel == RT_NULL) || (chip == RT_NULL) || (cfg == RT_NULL))
    {
        return -RT_EINVAL;
    }
    if ((cfg->digits == 0u) || (cfg->digits > SEG_PANEL_MAX_DIGITS))
    {
        return -RT_EINVAL;
    }
    for (i = 0u; i < cfg->digits; i++)
    {
        if (cfg->grid_map[i] >= TM1640_GRID_NUM)
        {
            return -RT_EINVAL; /* GRID 编号越界 */
        }
    }
    for (i = 0u; i < 8u; i++)
    {
        if (cfg->seg_map[i] > 7u)
        {
            return -RT_EINVAL; /* 段位映射越界 */
        }
    }

    memset(panel, 0, sizeof(seg_panel_t));
    panel->chip = chip;
    panel->cfg = *cfg;

    if (rt_mutex_init(&panel->lock, "segpanel", RT_IPC_FLAG_PRIO) == RT_EOK)
    {
        panel->lock_ready = RT_TRUE;
    }

    panel->inited = RT_TRUE;

    /* 上电全灭 */
    seg_panel_clear(panel);
    seg_panel_flush(panel);

    return RT_EOK;
}

rt_err_t seg_panel_deinit(seg_panel_t *panel)
{
    if (panel == RT_NULL)
    {
        return -RT_EINVAL;
    }

    if (panel->lock_ready == RT_TRUE)
    {
        rt_mutex_detach(&panel->lock);
        panel->lock_ready = RT_FALSE;
    }
    panel->inited = RT_FALSE;

    return RT_EOK;
}

/* ================================================================== */
/* 基本写操作                                                          */
/* ================================================================== */
rt_err_t seg_panel_clear(seg_panel_t *panel)
{
    rt_uint8_t i;

    if ((panel == RT_NULL) || (panel->inited != RT_TRUE))
    {
        return -RT_EINVAL;
    }

    SEG_PANEL_LOCK(panel);
    for (i = 0u; i < panel->cfg.digits; i++)
    {
        seg_panel_commit(panel, i, SEG7_BLANK);
    }
    SEG_PANEL_UNLOCK(panel);

    return RT_EOK;
}

rt_err_t seg_panel_put_code(seg_panel_t *panel, rt_uint8_t pos, rt_uint8_t code)
{
    if ((panel == RT_NULL) || (panel->inited != RT_TRUE))
    {
        return -RT_EINVAL;
    }
    if (pos >= panel->cfg.digits)
    {
        return -RT_EINVAL;
    }

    SEG_PANEL_LOCK(panel);
    seg_panel_commit(panel, pos, code);
    SEG_PANEL_UNLOCK(panel);

    return RT_EOK;
}

rt_err_t seg_panel_put_digit(seg_panel_t *panel, rt_uint8_t pos, rt_uint8_t digit)
{
    return seg_panel_put_code(panel, pos, seg7_digit_code(digit));
}

rt_err_t seg_panel_put_char(seg_panel_t *panel, rt_uint8_t pos, char ch)
{
    return seg_panel_put_code(panel, pos, seg7_char_code(ch));
}

rt_err_t seg_panel_put_str(seg_panel_t *panel, rt_uint8_t pos, const char *str, rt_uint8_t max_len)
{
    rt_uint8_t i;

    if ((panel == RT_NULL) || (str == RT_NULL) || (panel->inited != RT_TRUE))
    {
        return -RT_EINVAL;
    }

    SEG_PANEL_LOCK(panel);
    for (i = 0u; (i < max_len) && (str[i] != '\0'); i++)
    {
        seg_panel_commit(panel, (rt_uint8_t)(pos + i), seg7_char_code(str[i]));
    }
    SEG_PANEL_UNLOCK(panel);

    return RT_EOK;
}

rt_err_t seg_panel_put_dp(seg_panel_t *panel, rt_uint8_t pos, rt_bool_t on)
{
    rt_uint8_t code;

    if ((panel == RT_NULL) || (panel->inited != RT_TRUE))
    {
        return -RT_EINVAL;
    }
    if (pos >= panel->cfg.digits)
    {
        return -RT_EINVAL;
    }

    SEG_PANEL_LOCK(panel);
    code = panel->shadow[pos];
    if (on == RT_TRUE)
    {
        code = seg7_add_dp(code);
    }
    else
    {
        code = seg7_del_dp(code);
    }
    seg_panel_commit(panel, pos, code);
    SEG_PANEL_UNLOCK(panel);

    return RT_EOK;
}

/* ================================================================== */
/* 数值字段渲染                                                        */
/* ================================================================== */
rt_err_t seg_panel_put_field(seg_panel_t *panel, const seg_field_cfg_t *field, rt_int32_t value)
{
    rt_uint32_t v;
    rt_uint32_t limit = 1u;
    rt_bool_t neg = RT_FALSE;
    rt_uint8_t i;
    rt_uint8_t int_len;
    rt_uint8_t dp_idx;

    if ((panel == RT_NULL) || (field == RT_NULL) || (panel->inited != RT_TRUE))
    {
        return -RT_EINVAL;
    }
    if (seg_panel_field_check(panel, field) != RT_TRUE)
    {
        return -RT_EINVAL;
    }

    if (value < 0)
    {
        neg = RT_TRUE;
        v = (rt_uint32_t)(-value);
    }
    else
    {
        v = (rt_uint32_t)value;
    }

    /* 溢出饱和：正数最多 width 位，负数要给负号留一位 */
    for (i = 0u; i < (rt_uint8_t)(field->width - ((neg == RT_TRUE) ? 1u : 0u)); i++)
    {
        limit *= 10u;
    }
    limit -= 1u;
    if (v > limit)
    {
        v = limit;
    }

    int_len = (rt_uint8_t)(field->width - field->decimals);
    dp_idx = (field->decimals > 0u) ? (rt_uint8_t)(int_len - 1u) : 0xFFu;

    SEG_PANEL_LOCK(panel);

    if ((field->blank_when_zero == RT_TRUE) && (v == 0u) && (neg != RT_TRUE))
    {
        /* 数值为 0 时整字段熄灭 */
        for (i = 0u; i < field->width; i++)
        {
            seg_panel_commit(panel, (rt_uint8_t)(field->pos + i), SEG7_BLANK);
        }
        SEG_PANEL_UNLOCK(panel);
        return RT_EOK;
    }

    /* 从右往左填数，低位固定在字段最右边 */
    for (i = field->width; i > 0u; i--)
    {
        rt_uint8_t idx = (rt_uint8_t)(i - 1u); /* 字段内位置：0 = 最左 */
        rt_uint8_t pos = (rt_uint8_t)(field->pos + idx);
        rt_uint8_t digit = (rt_uint8_t)(v % 10u);
        rt_uint8_t code = seg7_digit_code(digit);

        v /= 10u;

        if (idx < int_len)
        {
            /* 整数位：本位数与更高位全为 0 时熄灭（前导零），
             * 但整数部分的最低位始终显示，保证 0.5 能显示成 "0.5" */
            if ((field->leading_zero != RT_TRUE) && (digit == 0u) && (v == 0u) && ((rt_uint8_t)(idx + 1u) < int_len))
            {
                code = SEG7_BLANK;
            }
            /* 小数点在最后一个整数位上 */
            if (idx == dp_idx)
            {
                code = seg7_add_dp(code);
            }
        }
        /* idx >= int_len 为小数位，始终显示 */

        seg_panel_commit(panel, pos, code);
    }

    /* 负号：占用字段最左边一位 */
    if (neg == RT_TRUE)
    {
        seg_panel_commit(panel, field->pos, SEG7_MINUS);
    }

    SEG_PANEL_UNLOCK(panel);

    return RT_EOK;
}

rt_err_t seg_panel_blank_field(seg_panel_t *panel, const seg_field_cfg_t *field)
{
    rt_uint8_t i;

    if ((panel == RT_NULL) || (field == RT_NULL) || (panel->inited != RT_TRUE))
    {
        return -RT_EINVAL;
    }
    if (seg_panel_field_check(panel, field) != RT_TRUE)
    {
        return -RT_EINVAL;
    }

    SEG_PANEL_LOCK(panel);
    for (i = 0u; i < field->width; i++)
    {
        seg_panel_commit(panel, (rt_uint8_t)(field->pos + i), SEG7_BLANK);
    }
    SEG_PANEL_UNLOCK(panel);

    return RT_EOK;
}

/* ================================================================== */
/* 刷新 / 调试                                                         */
/* ================================================================== */
rt_err_t seg_panel_flush(seg_panel_t *panel)
{
    if ((panel == RT_NULL) || (panel->inited != RT_TRUE))
    {
        return -RT_EINVAL;
    }

    return tm1640_flush(panel->chip);
}

rt_uint8_t seg_panel_get_code(seg_panel_t *panel, rt_uint8_t pos)
{
    if ((panel == RT_NULL) || (pos >= panel->cfg.digits))
    {
        return SEG7_BLANK;
    }
    return panel->shadow[pos];
}
