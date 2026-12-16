# BSP 层说明

- `include/`：对外 BSP API 与板级配置：
  - `board_config.h`：板卡参数、串口/I2C/TM1640/GPIO 引脚、外挂器件地址
  - `bsp.h` / `bsp_led.h` / `bsp_io.h` / `bsp_ext_input.h`
- `gd32f425/`：GD32F425 + Interface_Board 的具体实现：
  - `board.c / board.h`：时钟/SysTick/堆/RT-Thread 板级初始化（`rt_hw_board_init`）
  - `bsp_delay.c`：DWT 微秒延时，实现 `rt_hw_us_delay()`
  - `drv_usart.c`：RT-Thread 串口驱动（uart0 控制台 + uart1/uart2/uart3 9600）
  - `drv_soft_i2c.c`：RT-Thread 软件 I2C 驱动（i2c1/i2c2）
  - `drv_gpio.c`：RT-Thread PIN 驱动
  - `bsp_io.c`：O01~O12 / IN01~IN06 GPIO 输入输出
  - `bsp_ext_input.c`：两片 TCA9535 组合为 32 位扩展输入
  - `bsp_led.c`：LED 抽象接口实现
  - `startup_gd32f4xx.s`、`linker_scripts/gd32f425.ld`：启动与链接脚本

## 移植新板卡步骤

1. 复制 `gd32f425/` 并重命名为新板卡目录，更新 `bsp/CMakeLists.txt` 的 `add_subdirectory`
2. 修改新板卡的 `bsp/include/board_config.h`（引脚/外设/器件地址）与链接脚本
3. 按需调整 `libraries/CMakeLists.txt` 中的晶振宏与 `system_gd32f4xx.c` 时钟选择
4. 外挂芯片驱动保持在 `drivers/`，保持 `bsp/include/` 对外 API 不变，应用层代码即可直接复用
