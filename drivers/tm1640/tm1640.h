/*
 * tm1640.h - TM1640 芯片驱动（纯芯片层，不含任何业务/布局信息）
 *
 * TM1640: 16 个 GRID(位选) x 8 个 SEG(段选) = 128 bit 显示 RAM，
 *         串行接口 2 线（DIN / SCLK），地址自动增加模式下一次可连续写 16 字节。
 *
 * 数据结构：reg[0..15] 对应 GRID1..GRID16，一个字节 = SEG1..SEG8，
 *           bit0 = SEG1(a) ... bit6 = SEG7(g), bit7 = SEG8(dp)。
 *
 * 使用流程：
 *      tm1640_t disp;
 *      tm1640_cfg_t cfg = { .din_pin = ..., .sclk_pin = ...,
 *                           .brightness = 5, .display_on = RT_TRUE };
 *      tm1640_init(&disp, &cfg);
 *      tm1640_set_grid(&disp, 0, 0x3F);   // 影子寄存器，多任务安全
 *      tm1640_flush(&disp);               // 一次性刷进芯片
 *
 * Copyright (c) 2024, MIT License
 */
#ifndef __TM1640_H__
#define __TM1640_H__

#include <rtthread.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ------------------------------------------------------------------ */
/* 版本指纹：确认烧进去的到底是不是这份驱动（排障时第一眼看这个）        */
/* ------------------------------------------------------------------ */
#define TM1640_DRIVER_VERSION "1.3.0"

/* ------------------------------------------------------------------ */
/* 芯片能力与命令字                                                     */
/* ------------------------------------------------------------------ */
#define TM1640_GRID_NUM 12u      /* GRID1 .. GRID16 */
#define TM1640_SEG_NUM 8u        /* SEG1 .. SEG8 (a..g, dp) */
#define TM1640_BRIGHTNESS_MIN 0u /* 最暗 (1/16 占空) */
#define TM1640_BRIGHTNESS_MAX 7u /* 最亮 (14/16 占空) */

#define TM1640_CMD_DATA_AUTOINC                                                \
  0x40u                               /* 数据命令：写显示寄存器，地址自动 +1 \
                                       */
#define TM1640_CMD_DATA_FIXED 0x44u   /* 数据命令：写显示寄存器，地址固定 */
#define TM1640_CMD_DATA_TEST 0x48u    /* 数据命令：测试模式（全亮，调试用） */
#define TM1640_CMD_ADDR_BASE 0xC0u    /* 地址命令：0xC0 + N 指向 GRID(N+1) */
#define TM1640_CMD_DISP_OFF 0x80u     /* 显示控制：关显示 */
#define TM1640_CMD_DISP_ON_BASE 0x88u /* 显示控制：0x88 | 亮度(0..7) 开显示 */

/* ------------------------------------------------------------------ */
/* 位操作总线：默认用 rt_pin 实现；也可以自己填函数指针（换 SPI / 直写寄存器）
 */
/* ------------------------------------------------------------------ */
typedef void (*tm1640_write_fn)(void *user, rt_bool_t level);
typedef void (*tm1640_delay_fn)(void *user, rt_uint32_t us);

typedef struct tm1640_bus {
  tm1640_write_fn din_write;  /* DIN 输出一个电平 */
  tm1640_write_fn sclk_write; /* SCLK 输出一个电平 */
  tm1640_delay_fn delay_us;   /* 微秒延时（传 NULL 用 rt_hw_us_delay 默认实现） */
  void *user;                 /* 传给上面三个回调的上下文 */
} tm1640_bus_t;

/* ------------------------------------------------------------------ */
/* 初始化配置                                                          */
/* ------------------------------------------------------------------ */
typedef struct {
  rt_base_t din_pin;       /* DIN  引脚：rt_pin 编号（GD32: GET_PIN(B, 7)） */
  rt_base_t sclk_pin;      /* SCLK 引脚：rt_pin 编号（GD32: GET_PIN(B, 6)） */
  rt_uint8_t brightness;   /* 亮度 0..7，超范围自动钳位 */
  rt_bool_t display_on;    /* 初始化后是否立即点亮 */
  const tm1640_bus_t *bus; /* RT_NULL = 使用内置 rt_pin 位操作 */
} tm1640_cfg_t;

/* ------------------------------------------------------------------ */
/* 设备实例                                                            */
/* ------------------------------------------------------------------ */
typedef struct tm1640 {
  rt_base_t din_pin;
  rt_base_t sclk_pin;
  rt_uint8_t brightness; /* 0..7 */
  rt_bool_t display_on;
  rt_bool_t ctrl_dirty; /* 显示控制命令需要重发 */

  rt_uint8_t reg[TM1640_GRID_NUM]; /* 影子寄存器 (与芯片镜像) */
  rt_bool_t dirty;                 /* 影子寄存器有改动待刷新 */

  const tm1640_bus_t *bus;  /* 实际使用的总线 */
  tm1640_bus_t default_bus; /* bus == RT_NULL 时使用 */

  rt_uint8_t idle_din;  /* 初始化后 DIN 空闲电平回读（排障用，期望 1） */
  rt_uint8_t idle_sclk; /* 初始化后 SCLK 空闲电平回读（排障用，期望 1） */

  struct rt_mutex lock; /* 保护 reg[] / 串行时序 */
  rt_bool_t lock_ready;
  rt_bool_t inited;
} tm1640_t;

/* ------------------------------------------------------------------ */
/* API                                                                 */
/* ------------------------------------------------------------------ */

/**
 * @brief 初始化 TM1640（含引脚初始化、清屏、按配置开显示）
 * @param tm  设备实例（由调用者分配，可为静态变量）
 * @param cfg 配置参数
 * @return RT_EOK 成功，-RT_EINVAL 参数错误
 */
rt_err_t tm1640_init(tm1640_t *tm, const tm1640_cfg_t *cfg);

/**
 * @brief 关闭显示并释放互斥量（引脚保持空闲电平）
 */
rt_err_t tm1640_deinit(tm1640_t *tm);

/**
 * @brief 设置单个 GRID 的段码（只改影子寄存器，不产生总线时序）
 * @param grid 0..15 对应 GRID1..GRID16
 * @param seg_bits bit0=SEG1(a) ... bit7=SEG8(dp)
 */
rt_err_t tm1640_set_grid(tm1640_t *tm, rt_uint8_t grid, rt_uint8_t seg_bits);

/**
 * @brief 一次写入全部 16 个 GRID（只改影子寄存器）
 */
rt_err_t tm1640_write_all(tm1640_t *tm, const rt_uint8_t regs[TM1640_GRID_NUM]);

/**
 * @brief 把影子寄存器刷进芯片（线程安全，只在有改动时真正跑时序）
 */
rt_err_t tm1640_flush(tm1640_t *tm);

/**
 * @brief 清屏（16 个 GRID 全灭）并立即刷新
 */
rt_err_t tm1640_clear(tm1640_t *tm);

/**
 * @brief 设置亮度 0..7，立即生效
 */
rt_err_t tm1640_set_brightness(tm1640_t *tm, rt_uint8_t brightness);

/**
 * @brief 开 / 关显示
 */
rt_err_t tm1640_display_on(tm1640_t *tm);
rt_err_t tm1640_display_off(tm1640_t *tm);
rt_bool_t tm1640_is_display_on(tm1640_t *tm);

/**
 * @brief 进入 / 退出测试模式（所有 SEG 全亮，用来排查硬件连线与电源）
 */
rt_err_t tm1640_test_mode(tm1640_t *tm, rt_bool_t enable);

/**
 * @brief 强制下一次 flush 重写全部 16 个寄存器 + 重发显示控制命令
 *        （用于总线被干扰、引脚被手工翻转后重新同步芯片状态）
 */
rt_err_t tm1640_invalidate(tm1640_t *tm);

#ifdef __cplusplus
}
#endif

#endif /* __TM1640_H__ */
