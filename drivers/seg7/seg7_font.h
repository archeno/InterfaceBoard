/*
 * seg7_font.h - 七段(a..g + dp)段码字库与段位重映射
 *
 * 段码定义（与 TM1640 的 SEG1..SEG8 一一对应）：
 *      bit0 = SEG1 = a     bit4 = SEG5 = e
 *      bit1 = SEG2 = b     bit5 = SEG6 = f
 *      bit2 = SEG3 = c     bit6 = SEG7 = g
 *      bit3 = SEG4 = d     bit7 = SEG8 = dp
 *
 * 若实际板子 SEGx 与 a..dp 的对应关系不同，用 seg7_remap() 做一次映射即可，
 * 不需要改动字库本身。
 *
 * Copyright (c) 2024, MIT License
 */
#ifndef __SEG7_FONT_H__
#define __SEG7_FONT_H__

#include <stdint.h>
#include <rtthread.h>

#ifdef __cplusplus
extern "C" {
#endif

#define SEG7_A          (0x01u)
#define SEG7_B          (0x02u)
#define SEG7_C          (0x04u)
#define SEG7_D          (0x08u)
#define SEG7_E          (0x10u)
#define SEG7_F          (0x20u)
#define SEG7_G          (0x40u)
#define SEG7_DP         (0x80u)

#define SEG7_BLANK      (0x00u)         /* 全灭（空格） */
#define SEG7_MINUS      (SEG7_G)        /* "-" 负号 */

/**
 * @brief 取 0..9 的段码（0..9 之外返回 SEG7_BLANK）
 */
rt_uint8_t seg7_digit_code(rt_uint8_t digit);

/**
 * @brief 取 ASCII 字符的段码；不支持的字符返回 SEG7_BLANK
 *        支持: '0'..'9' 'A' 'b' 'C' 'd' 'E' 'F' 'H' 'L' 'n' 'o' 'P'
 *              'r' 't' 'U' 'y' '-' '_' '.'(仅 dp) ' '(空格)
 */
rt_uint8_t seg7_char_code(char ch);

/**
 * @brief 给段码加上小数点
 */
rt_inline rt_uint8_t seg7_add_dp(rt_uint8_t code)
{
    return (rt_uint8_t)(code | SEG7_DP);
}

/**
 * @brief 去掉小数点
 */
rt_inline rt_uint8_t seg7_del_dp(rt_uint8_t code)
{
    return (rt_uint8_t)(code & (rt_uint8_t)(~SEG7_DP));
}

/**
 * @brief 段位重映射：把逻辑段码转成物理 bit 排列
 * @param code 逻辑段码（bit0=a ... bit7=dp）
 * @param map  map[i] = 逻辑段 i(a..dp) 对应的物理 bit 位置(0..7)
 * @return 物理段码
 *
 * 例：若硬件把 dp 接到 SEG1、a 接到 SEG2 …，则 map = {1,2,3,4,5,6,7,0}
 */
rt_uint8_t seg7_remap(rt_uint8_t code, const rt_uint8_t map[8]);

#ifdef __cplusplus
}
#endif

#endif /* __SEG7_FONT_H__ */
