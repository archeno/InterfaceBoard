#ifndef BOARD_H__
#define BOARD_H__

#include "gd32f4xx.h"
#include "gd32f4xx_exti.h"
#include "board_config.h"
#include "drv_gpio.h"
#include "drv_usart.h"

#define GD32_SRAM_START             0x20000000U
#define GD32_SRAM_END               (GD32_SRAM_START + BSP_SRAM_SIZE_KB * 1024U)

extern int __bss_end;
#define HEAP_BEGIN                  ((void *)&__bss_end)
#define HEAP_END                    ((void *)GD32_SRAM_END)

void bsp_delay_init(void);

#endif /* BOARD_H__ */
