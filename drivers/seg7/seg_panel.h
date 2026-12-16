/*
 * seg_panel.h - 多位数码管“面板”抽象层（与 TM1640 芯片无关，也与具体业务无关）
 *
 * 职责：
 *   1. 描述“逻辑位号(0 = 最左) → TM1640 GRID”的对应关系；
 *   2. 描述“逻辑段(a..dp) → TM1640 SEG bit”的对应关系；
 *   3. 提供字符 / 数字 / 定点小数字段的渲染，并维护影子缓冲。
 *
 * 有了这一层，换面板（4 位、8 位、12 位）、换接线顺序都只改配置，不动业务代码。
 *
 * Copyright (c) 2024, MIT License
 */
#ifndef __SEG_PANEL_H__
#define __SEG_PANEL_H__

#include <rtthread.h>
#include "tm1640.h"
#include "seg7_font.h"

#ifdef __cplusplus
extern "C"
{
#endif

#define SEG_PANEL_MAX_DIGITS 16u

    /* ------------------------------------------------------------------ */
    /* 面板硬件描述                                                        */
    /* ------------------------------------------------------------------ */
    typedef struct
    {
        rt_uint8_t digits;                         /* 有效位数 1..16 */
        rt_uint8_t grid_map[SEG_PANEL_MAX_DIGITS]; /* 逻辑位(左→右) → GRID 编号 0..15 */
        rt_uint8_t seg_map[8];                     /* 逻辑段 a..dp → 物理 SEG bit 0..7 */
        const char *name;                          /* 调试用名字，可为 RT_NULL */
    } seg_panel_cfg_t;

    /* ------------------------------------------------------------------ */
    /* 数值字段描述（供 seg_panel_put_field 使用）                          */
    /* ------------------------------------------------------------------ */
    typedef struct
    {
        rt_uint8_t pos;            /* 字段起始逻辑位（0 = 最左） */
        rt_uint8_t width;          /* 字段占用的位数 */
        rt_uint8_t decimals;       /* 小数位数：0 = 整数；1 = 一位小数(如 3.5) */
        rt_bool_t leading_zero;    /* RT_TRUE: 前导补 0（如故障码 02）；RT_FALSE: 前导熄灭 */
        rt_bool_t blank_when_zero; /* RT_TRUE: 数值为 0 时整字段熄灭 */
    } seg_field_cfg_t;

    /* ------------------------------------------------------------------ */
    /* 面板实例                                                            */
    /* ------------------------------------------------------------------ */
    typedef struct seg_panel
    {
        tm1640_t *chip;
        seg_panel_cfg_t cfg;
        rt_uint8_t shadow[SEG_PANEL_MAX_DIGITS]; /* 逻辑段码镜像 */
        struct rt_mutex lock;
        rt_bool_t lock_ready;
        rt_bool_t inited;
    } seg_panel_t;

    /* ------------------------------------------------------------------ */
    /* API                                                                 */
    /* ------------------------------------------------------------------ */

    /**
 * @brief 初始化面板（会校验 grid_map / seg_map 的合法性）
 */
    rt_err_t seg_panel_init(seg_panel_t *panel, tm1640_t *chip, const seg_panel_cfg_t *cfg);
    rt_err_t seg_panel_deinit(seg_panel_t *panel);

    /**
 * @brief 全部熄灭（只改镜像，需调用 seg_panel_flush 生效）
 */
    rt_err_t seg_panel_clear(seg_panel_t *panel);

    /**
 * @brief 写任意段码到一个逻辑位
 */
    rt_err_t seg_panel_put_code(seg_panel_t *panel, rt_uint8_t pos, rt_uint8_t code);

    /**
 * @brief 写 0..9 数字到一个逻辑位
 */
    rt_err_t seg_panel_put_digit(seg_panel_t *panel, rt_uint8_t pos, rt_uint8_t digit);

    /**
 * @brief 写 ASCII 字符到一个逻辑位
 */
    rt_err_t seg_panel_put_char(seg_panel_t *panel, rt_uint8_t pos, char ch);

    /**
 * @brief 从 pos 开始写一串 ASCII 字符
 */
    rt_err_t seg_panel_put_str(seg_panel_t *panel, rt_uint8_t pos, const char *str, rt_uint8_t max_len);

    /**
 * @brief 单独控制某个逻辑位的小数点
 */
    rt_err_t seg_panel_put_dp(seg_panel_t *panel, rt_uint8_t pos, rt_bool_t on);

    /**
 * @brief 渲染一个数值字段（自动处理前导零、小数点、负号、溢出饱和）
 * @param value 已按 decimals 放大好的整数，如 decimals=1 时 35 表示 3.5
 */
    rt_err_t seg_panel_put_field(seg_panel_t *panel, const seg_field_cfg_t *field, rt_int32_t value);

    /**
 * @brief 熄灭整个字段（用于闪烁、字段无效等场景）
 */
    rt_err_t seg_panel_blank_field(seg_panel_t *panel, const seg_field_cfg_t *field);

    /**
 * @brief 把面板镜像刷进 TM1640（无改动时不产生总线时序）
 */
    rt_err_t seg_panel_flush(seg_panel_t *panel);

    /**
 * @brief 读取逻辑位当前的段码镜像（调试用）
 */
    rt_uint8_t seg_panel_get_code(seg_panel_t *panel, rt_uint8_t pos);

#ifdef __cplusplus
}
#endif

#endif /* __SEG_PANEL_H__ */
