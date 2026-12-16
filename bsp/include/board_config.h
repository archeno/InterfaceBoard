#ifndef BOARD_CONFIG_H__
#define BOARD_CONFIG_H__

/* Interface_Board 板级硬件配置，移植到新板卡时主要修改本文件 */

#define BSP_BOARD_NAME         "Interface_Board"

/* 外部晶振频率，需与 system_gd32f4xx.c 中的时钟配置保持一致 */
#define BSP_HXTAL_HZ           8000000U
#define BSP_SRAM_SIZE_KB       192U

/* 控制台串口：USART0，PA9(TX) / PA10(RX)，AF7，115200 */
#define BSP_CONSOLE_UART_INDEX 0

/* 外部串口：USART1 / USART2 / UART3，9600 8N1 */
#define BSP_UART1_BAUD_RATE    9600U
#define BSP_UART1_GPIO_PORT    GPIOA
#define BSP_UART1_AF           GPIO_AF_7
#define BSP_UART1_TX_PIN       GPIO_PIN_2
#define BSP_UART1_RX_PIN       GPIO_PIN_3

#define BSP_UART2_BAUD_RATE    9600U
#define BSP_UART2_GPIO_PORT    GPIOC
#define BSP_UART2_AF           GPIO_AF_7
#define BSP_UART2_TX_PIN       GPIO_PIN_10
#define BSP_UART2_RX_PIN       GPIO_PIN_11

#define BSP_UART3_BAUD_RATE    9600U
#define BSP_UART3_GPIO_PORT    GPIOA
#define BSP_UART3_AF           GPIO_AF_8
#define BSP_UART3_TX_PIN       GPIO_PIN_0
#define BSP_UART3_RX_PIN       GPIO_PIN_1

/* 软件 I2C1：PB10(SCL) / PB11(SDA)，连接两片 TCA9535WR */
#define BSP_I2C1_BUS_NAME      "i2c1"
#define BSP_I2C1_SCL_PORT      B
#define BSP_I2C1_SCL_PIN       10
#define BSP_I2C1_SDA_PORT      B
#define BSP_I2C1_SDA_PIN       11

/* 软件 I2C2：PA8(SCL) / PC9(SDA)，连接 EEPROM AT24C02 */
#define BSP_I2C2_BUS_NAME      "i2c2"
#define BSP_I2C2_SCL_PORT      A
#define BSP_I2C2_SCL_PIN       8
#define BSP_I2C2_SDA_PORT      C
#define BSP_I2C2_SDA_PIN       9

/* 外挂器件地址与所在总线 */
#define BSP_AT24C02_BUS_NAME   BSP_I2C2_BUS_NAME
#define BSP_AT24C02_ADDR       0x50U /* A2=A1=A0=0 */

#define BSP_TCA9535_BUS_NAME   BSP_I2C1_BUS_NAME
#define BSP_TCA9535_CHIP0_ADDR 0x20U /* A2=A1=A0=0 */
#define BSP_TCA9535_CHIP1_ADDR 0x21U /* A2=A1=A0=001 */

/* TM1640：PB7(DIN) / PB6(SCLK)，驱动 12 位共阴数码管 */
#define BSP_TM1640_DIN_PORT    B
#define BSP_TM1640_DIN_PIN     7
#define BSP_TM1640_SCLK_PORT   B
#define BSP_TM1640_SCLK_PIN    6
#define BSP_TM1640_BRIGHTNESS  3U

/* 状态指示灯：PC13 */
#define BSP_LED0_PORT          C
#define BSP_LED0_PIN           13
#define BSP_LED0_ACTIVE_LEVEL  0 /* 0 = 低电平点亮，1 = 高电平点亮 */

/* GPIO 输出 O01..O12 */
#define BSP_DO_COUNT           12U
#define BSP_DO01_PORT          A
#define BSP_DO01_PIN           4
#define BSP_DO02_PORT          A
#define BSP_DO02_PIN           5
#define BSP_DO03_PORT          A
#define BSP_DO03_PIN           6
#define BSP_DO04_PORT          A
#define BSP_DO04_PIN           7
#define BSP_DO05_PORT          C
#define BSP_DO05_PIN           4
#define BSP_DO06_PORT          C
#define BSP_DO06_PIN           5
#define BSP_DO07_PORT          B
#define BSP_DO07_PIN           0
#define BSP_DO08_PORT          B
#define BSP_DO08_PIN           1
#define BSP_DO09_PORT          B
#define BSP_DO09_PIN           2
#define BSP_DO10_PORT          B
#define BSP_DO10_PIN           12
#define BSP_DO11_PORT          B
#define BSP_DO11_PIN           13
#define BSP_DO12_PORT          B
#define BSP_DO12_PIN           14

/* GPIO 输入 IN01..IN06 */
#define BSP_DI_COUNT           6U
#define BSP_DI01_PORT          A
#define BSP_DI01_PIN           12
#define BSP_DI02_PORT          A
#define BSP_DI02_PIN           11
#define BSP_DI03_PORT          C
#define BSP_DI03_PIN           8
#define BSP_DI04_PORT          C
#define BSP_DI04_PIN           7
#define BSP_DI05_PORT          C
#define BSP_DI05_PIN           6
#define BSP_DI06_PORT          B
#define BSP_DI06_PIN           15

#endif /* BOARD_CONFIG_H__ */
