/*
 * tm1640.c - TM1640 芯片驱动实现（位操作 / 命令帧 / 影子寄存器）
 *
 * Copyright (c) 2024, MIT License
 */
#include <rtdevice.h>
#include <rtthread.h>
#include <rthw.h>
#include <string.h>

#include "tm1640.h"

#ifndef TM1640_DELAY_US
#define TM1640_DELAY_US 1u
#endif

#ifdef RT_USING_PIN
/* 默认总线需要的引脚框架一定存在 */
#else
#error                                                                         \
    "TM1640 默认位操作实现依赖 RT_USING_PIN；若不用 rt_pin 请通过 tm1640_cfg_t.bus 传入自定义总线"
#endif

#define TM1640_LOCK(tm)                                                        \
  do {                                                                         \
    if ((tm)->lock_ready) {                                                    \
      rt_mutex_take(&(tm)->lock, RT_WAITING_FOREVER);                          \
    }                                                                          \
  } while (0)

#define TM1640_UNLOCK(tm)                                                      \
  do {                                                                         \
    if ((tm)->lock_ready) {                                                    \
      rt_mutex_release(&(tm)->lock);                                           \
    }                                                                          \
  } while (0)

/* ================================================================== */
/* 1. 默认总线：基于 rt_pin 的位操作                                     */
/* ================================================================== */
static void tm1640_default_din(void *user, rt_bool_t level) {
  tm1640_t *tm = (tm1640_t *)user;
  rt_pin_write(tm->din_pin, (level == RT_TRUE) ? PIN_HIGH : PIN_LOW);
}

static void tm1640_default_sclk(void *user, rt_bool_t level) {
  tm1640_t *tm = (tm1640_t *)user;
  rt_pin_write(tm->sclk_pin, (level == RT_TRUE) ? PIN_HIGH : PIN_LOW);
}

/* ================================================================== */
/* 2. 时序底层                                                          */
/* ================================================================== */
rt_inline void tm1640_din(tm1640_t *tm, rt_uint8_t level) {
  tm->bus->din_write(tm->bus->user, (level != 0u) ? RT_TRUE : RT_FALSE);
}

rt_inline void tm1640_sclk(tm1640_t *tm, rt_uint8_t level) {
  tm->bus->sclk_write(tm->bus->user, (level != 0u) ? RT_TRUE : RT_FALSE);
}

rt_inline void tm1640_dly(tm1640_t *tm) {
  if (tm->bus->delay_us != RT_NULL) {
    tm->bus->delay_us(tm->bus->user, TM1640_DELAY_US);
  } else {
    rt_hw_us_delay(TM1640_DELAY_US);
  }
}

/* 起始条件：SCLK 高电平期间，DIN 由高变低 */
static void tm1640_start(tm1640_t *tm) {
  tm1640_din(tm, 1u);
  tm1640_sclk(tm, 1u);
  tm1640_dly(tm);
  tm1640_din(tm, 0u);
  tm1640_dly(tm);
  tm1640_sclk(tm, 0u);
  tm1640_dly(tm);
}

/* 结束条件：SCLK 高电平期间，DIN 由低变高 */
static void tm1640_stop(tm1640_t *tm) {
  tm1640_sclk(tm, 0u);
  tm1640_dly(tm);
  tm1640_din(tm, 0u);
  tm1640_dly(tm);
  tm1640_sclk(tm, 1u);
  tm1640_dly(tm);
  tm1640_din(tm, 1u);
  tm1640_dly(tm);
}

/* 发送一个字节：LSB 先出，SCLK 上升沿写入 */
static void tm1640_send_byte(tm1640_t *tm, rt_uint8_t dat) {
  rt_uint8_t i;

  for (i = 0u; i < 8u; i++) {
    tm1640_sclk(tm, 0u); /* 时钟拉低，准备数据 */
    tm1640_din(tm, (dat & 0x01u) ? 1u : 0u);
    tm1640_dly(tm);
    tm1640_sclk(tm, 1u); /* 上升沿，芯片采样 */
    tm1640_dly(tm);
    dat >>= 1; /* LSB first */
  }

  tm1640_sclk(tm, 0u);
  tm1640_din(tm, 1u); /* 释放数据线 */

#if TM1640_ENABLE_ACK_CLOCK
  tm1640_dly(tm);
  tm1640_sclk(tm, 1u); /* 第 9 个时钟（芯片无应答，忽略即可） */
  tm1640_dly(tm);
  tm1640_sclk(tm, 0u);
#endif
  tm1640_dly(tm);
}

/* 单条命令帧： start + cmd + stop */
static void tm1640_send_cmd(tm1640_t *tm, rt_uint8_t cmd) {
  tm1640_start(tm);
  tm1640_send_byte(tm, cmd);
  tm1640_stop(tm);
}

/* 写显示寄存器帧： 数据命令(0x40) -> 起始 -> 0xC0 -> 16 字节 -> 结束 */
static void tm1640_write_regs(tm1640_t *tm, const rt_uint8_t *regs) {
  rt_uint32_t i;

  tm1640_send_cmd(tm, TM1640_CMD_DATA_AUTOINC);

  tm1640_start(tm);
  tm1640_send_byte(tm, TM1640_CMD_ADDR_BASE);
  for (i = 0u; i < TM1640_GRID_NUM; i++) {
    tm1640_send_byte(tm, regs[i]);
  }
  tm1640_stop(tm);
}

/* 重发显示控制命令（开关 / 亮度） */
static void tm1640_update_ctrl(tm1640_t *tm) {
  rt_uint8_t cmd;

  if (tm->display_on == RT_TRUE) {
    cmd = (rt_uint8_t)(TM1640_CMD_DISP_ON_BASE | (tm->brightness & 0x07u));
  } else {
    cmd = TM1640_CMD_DISP_OFF;
  }

  tm1640_send_cmd(tm, cmd);
  tm->ctrl_dirty = RT_FALSE;
}

/* 无锁刷新（内部使用） */
static void tm1640_flush_nolock(tm1640_t *tm) {
  if (tm->dirty == RT_TRUE) {
    tm1640_write_regs(tm, tm->reg);
    tm->dirty = RT_FALSE;
  }

  if (tm->ctrl_dirty == RT_TRUE) {
    tm1640_update_ctrl(tm);
  }
}

/* ================================================================== */
/* 3. 对外 API                                                          */
/* ================================================================== */
rt_err_t tm1640_init(tm1640_t *tm, const tm1640_cfg_t *cfg) {
  if ((tm == RT_NULL) || (cfg == RT_NULL)) {
    return -RT_EINVAL;
  }

  memset(tm, 0, sizeof(tm1640_t));
  tm->din_pin = cfg->din_pin;
  tm->sclk_pin = cfg->sclk_pin;
  tm->brightness = (cfg->brightness > TM1640_BRIGHTNESS_MAX)
                       ? TM1640_BRIGHTNESS_MAX
                       : cfg->brightness;
  tm->display_on = RT_FALSE; /* 先按关屏初始化，最后再按配置点亮 */
  tm->dirty = RT_TRUE;
  tm->ctrl_dirty = RT_TRUE;

  if (cfg->bus != RT_NULL) {
    /* 用户自定义总线：无法回读引脚，标记为“未检测” */
    tm->bus = cfg->bus;
    tm->idle_din = 0xFFu;
    tm->idle_sclk = 0xFFu;
  } else {
    /* 默认总线：rt_pin */
    rt_pin_mode(cfg->din_pin, PIN_MODE_OUTPUT);
    rt_pin_mode(cfg->sclk_pin, PIN_MODE_OUTPUT);

    tm->default_bus.din_write = tm1640_default_din;
    tm->default_bus.sclk_write = tm1640_default_sclk;
    tm->default_bus.delay_us = RT_NULL; /* NULL -> 使用 rt_hw_us_delay() */
    tm->default_bus.user = tm;
    tm->bus = &tm->default_bus;

    /* 总线空闲电平：两根线都是高 */
    tm1640_din(tm, 1u);
    tm1640_sclk(tm, 1u);

    /* 回读自检：输出高却读回低，说明引脚被别的外设（I2C1/TIM4…）占用、
     * 或被外部电路拉低/短路，这时芯片肯定收不到正确的时序 */
    tm->idle_din =
        (rt_uint8_t)((rt_pin_read(cfg->din_pin) == PIN_HIGH) ? 1u : 0u);
    tm->idle_sclk =
        (rt_uint8_t)((rt_pin_read(cfg->sclk_pin) == PIN_HIGH) ? 1u : 0u);
  }

  /* 自定义总线若未提供 delay_us，tm1640_dly() 会自动走 rt_hw_us_delay() */
  if (rt_mutex_init(&tm->lock, "tm1640", RT_IPC_FLAG_PRIO) == RT_EOK) {
    tm->lock_ready = RT_TRUE;
  }

  tm->inited = RT_TRUE;

  /* 芯片上电默认关显示，先关屏 + 清 RAM，避免上电花屏 */
  tm1640_send_cmd(tm, TM1640_CMD_DISP_OFF);
  memset(tm->reg, 0x00, sizeof(tm->reg));
  tm1640_write_regs(tm, tm->reg);
  tm->dirty = RT_FALSE;

  /* 按配置点亮 */
  tm->display_on = (cfg->display_on == RT_TRUE) ? RT_TRUE : RT_FALSE;
  tm->ctrl_dirty = RT_TRUE;
  tm1640_flush_nolock(tm);

  return RT_EOK;
}

rt_err_t tm1640_deinit(tm1640_t *tm) {
  if (tm == RT_NULL) {
    return -RT_EINVAL;
  }

  tm1640_send_cmd(tm, TM1640_CMD_DISP_OFF);

  if (tm->lock_ready == RT_TRUE) {
    rt_mutex_detach(&tm->lock);
    tm->lock_ready = RT_FALSE;
  }

  tm->inited = RT_FALSE;
  return RT_EOK;
}

rt_err_t tm1640_set_grid(tm1640_t *tm, rt_uint8_t grid, rt_uint8_t seg_bits) {
  if ((tm == RT_NULL) || (tm->inited != RT_TRUE)) {
    return -RT_EINVAL;
  }
  if (grid >= TM1640_GRID_NUM) {
    return -RT_EINVAL;
  }

  TM1640_LOCK(tm);
  if (tm->reg[grid] != seg_bits) {
    tm->reg[grid] = seg_bits;
    tm->dirty = RT_TRUE;
  }
  TM1640_UNLOCK(tm);

  return RT_EOK;
}

rt_err_t tm1640_write_all(tm1640_t *tm,
                          const rt_uint8_t regs[TM1640_GRID_NUM]) {
  if ((tm == RT_NULL) || (regs == RT_NULL) || (tm->inited != RT_TRUE)) {
    return -RT_EINVAL;
  }

  TM1640_LOCK(tm);
  if (memcmp(tm->reg, regs, TM1640_GRID_NUM) != 0) {
    memcpy(tm->reg, regs, TM1640_GRID_NUM);
    tm->dirty = RT_TRUE;
  }
  TM1640_UNLOCK(tm);

  return RT_EOK;
}

rt_err_t tm1640_flush(tm1640_t *tm) {
  if ((tm == RT_NULL) || (tm->inited != RT_TRUE)) {
    return -RT_EINVAL;
  }

  TM1640_LOCK(tm);
  tm1640_flush_nolock(tm);
  TM1640_UNLOCK(tm);

  return RT_EOK;
}

rt_err_t tm1640_clear(tm1640_t *tm) {
  if ((tm == RT_NULL) || (tm->inited != RT_TRUE)) {
    return -RT_EINVAL;
  }

  TM1640_LOCK(tm);
  memset(tm->reg, 0x00, sizeof(tm->reg));
  tm->dirty = RT_TRUE;
  tm1640_flush_nolock(tm);
  TM1640_UNLOCK(tm);

  return RT_EOK;
}

rt_err_t tm1640_set_brightness(tm1640_t *tm, rt_uint8_t brightness) {
  if ((tm == RT_NULL) || (tm->inited != RT_TRUE)) {
    return -RT_EINVAL;
  }

  if (brightness > TM1640_BRIGHTNESS_MAX) {
    brightness = TM1640_BRIGHTNESS_MAX;
  }

  TM1640_LOCK(tm);
  if (tm->brightness != brightness) {
    tm->brightness = brightness;
    tm->ctrl_dirty = RT_TRUE;
  }
  TM1640_UNLOCK(tm);

  return RT_EOK;
}

rt_err_t tm1640_display_on(tm1640_t *tm) {
  if ((tm == RT_NULL) || (tm->inited != RT_TRUE)) {
    return -RT_EINVAL;
  }

  TM1640_LOCK(tm);
  if (tm->display_on != RT_TRUE) {
    tm->display_on = RT_TRUE;
    tm->ctrl_dirty = RT_TRUE;
  }
  TM1640_UNLOCK(tm);

  return RT_EOK;
}

rt_err_t tm1640_display_off(tm1640_t *tm) {
  if ((tm == RT_NULL) || (tm->inited != RT_TRUE)) {
    return -RT_EINVAL;
  }

  TM1640_LOCK(tm);
  if (tm->display_on != RT_FALSE) {
    tm->display_on = RT_FALSE;
    tm->ctrl_dirty = RT_TRUE;
  }
  TM1640_UNLOCK(tm);

  return RT_EOK;
}

rt_bool_t tm1640_is_display_on(tm1640_t *tm) {
  if (tm == RT_NULL) {
    return RT_FALSE;
  }
  return tm->display_on;
}

rt_err_t tm1640_invalidate(tm1640_t *tm) {
  if ((tm == RT_NULL) || (tm->inited != RT_TRUE)) {
    return -RT_EINVAL;
  }

  TM1640_LOCK(tm);
  tm->dirty = RT_TRUE;
  tm->ctrl_dirty = RT_TRUE;
  TM1640_UNLOCK(tm);

  return RT_EOK;
}

rt_err_t tm1640_test_mode(tm1640_t *tm, rt_bool_t enable) {
  if ((tm == RT_NULL) || (tm->inited != RT_TRUE)) {
    return -RT_EINVAL;
  }

  TM1640_LOCK(tm);
  tm1640_send_cmd(tm, (enable == RT_TRUE) ? TM1640_CMD_DATA_TEST
                                          : TM1640_CMD_DATA_AUTOINC);
  /* 退出测试模式后需要把正常数据重新写回 */
  if (enable != RT_TRUE) {
    tm->dirty = RT_TRUE;
    tm1640_flush_nolock(tm);
  }
  TM1640_UNLOCK(tm);

  return RT_EOK;
}
