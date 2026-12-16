/*
 * seg7_font.c - 七段段码字库实现
 *
 * Copyright (c) 2024, MIT License
 */
#include "seg7_font.h"

/* 0..9，bit0=a ... bit6=g，dp 单独处理 */
static const rt_uint8_t s_seg7_digits[10] =
{
    0x3Fu,  /* 0 */
    0x06u,  /* 1 */
    0x5Bu,  /* 2 */
    0x4Fu,  /* 3 */
    0x66u,  /* 4 */
    0x6Du,  /* 5 */
    0x7Du,  /* 6 */
    0x07u,  /* 7 */
    0x7Fu,  /* 8 */
    0x6Fu,  /* 9 */
};

rt_uint8_t seg7_digit_code(rt_uint8_t digit)
{
    if (digit > 9u)
    {
        return SEG7_BLANK;
    }
    return s_seg7_digits[digit];
}

rt_uint8_t seg7_char_code(char ch)
{
    if ((ch >= '0') && (ch <= '9'))
    {
        return s_seg7_digits[(rt_uint8_t)(ch - '0')];
    }

    switch (ch)
    {
    case 'A': case 'a': return 0x77u;
    case 'b': case 'B': return 0x7Cu;
    case 'C': case 'c': return 0x39u;
    case 'd': case 'D': return 0x5Eu;
    case 'E': case 'e': return 0x79u;
    case 'F': case 'f': return 0x71u;
    case 'H': case 'h': return 0x76u;
    case 'L': case 'l': return 0x38u;
    case 'n': case 'N': return 0x54u;
    case 'o': case 'O': return 0x5Cu;
    case 'P': case 'p': return 0x73u;
    case 'r': case 'R': return 0x50u;
    case 't': case 'T': return 0x78u;
    case 'U': case 'u': return 0x3Eu;
    case 'y': case 'Y': return 0x6Eu;
    case '-':           return SEG7_G;
    case '_':           return SEG7_D;
    case '.':           return SEG7_DP;
    case ' ':           return SEG7_BLANK;
    default:            return SEG7_BLANK;
    }
}

rt_uint8_t seg7_remap(rt_uint8_t code, const rt_uint8_t map[8])
{
    rt_uint8_t i;
    rt_uint8_t out = 0u;

    if (code == 0u)
    {
        return 0u;
    }

    for (i = 0u; i < 8u; i++)
    {
        if ((code & (rt_uint8_t)(1u << i)) != 0u)
        {
            out |= (rt_uint8_t)(1u << (map[i] & 0x07u));
        }
    }

    return out;
}
