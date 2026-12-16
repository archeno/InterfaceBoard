# Interface_Board 嵌入式工程模板

基于 **CMake + RT-Thread 5.0.1 + GD32F4xx 固件库** 的 GD32F425 模块化工程模板，BSP 与应用分层，方便移植到新板卡或继续扩展功能。

- MCU：GD32F425RET6（Cortex-M4，512KB Flash，192KB SRAM）
- 时钟：外部 8MHz 晶振（HXTAL），系统主频 200MHz
- 工具链：arm-none-eabi-gcc + Ninja（CMake Presets）
- RT-Thread：5.0.1（Kernel + Finsh/MSH + Serial/PIN/I2C 设备框架 + newlib 适配）
- GD32 固件库：GD32F4xx Firmware Library V3.0.0（标准外设库）
- 默认功能：UART0 控制台（115200 8N1）、LED 闪灯线程、硬件资源驱动初始化、MSH `led` / `hw` 命令

## 已接入硬件资源

| 模块 | 引脚 / 总线 | 说明 | 驱动/接口 |
|---|---|---|---|
| 控制台串口 | USART0 PA9/PA10 | 115200 8N1 | `bsp/gd32f425/drv_usart.c`，设备名 `uart0` |
| 外部串口 | USART1 PA2/PA3，USART2 PC10/PC11，UART3 PA0/PA1 | 9600 8N1 | `drv_usart.c`，设备名 `uart1`/`uart2`/`uart3` |
| 软件 I2C | I2C1 PB10(SCL)/PB11(SDA)，I2C2 PA8(SCL)/PC9(SDA) | RT-Thread I2C 总线 | `bsp/gd32f425/drv_soft_i2c.c`，总线名 `i2c1`/`i2c2` |
| EEPROM | AT24C02，I2C2，地址 `0x50` | 256B，页写 8B | `drivers/at24c02/` |
| IO 扩展输入 | 2 x TCA9535WR，I2C1，地址 `0x20`/`0x21` | 32 位外部输入 | `drivers/tca9535/` + `bsp/gd32f425/bsp_ext_input.c` |
| 数码管显示 | TM1640 DIN=PB7、SCLK=PB6 | 12 位共阴数码管 | `drivers/tm1640/` + `drivers/seg7/` + `applications/app_display.c` |
| 开关量输出 | O01..O12（PA4~PA7、PC4/PC5、PB0~PB2、PB12~PB14） | GPIO 输出 | `bsp_io.h` / `bsp_io.c` |
| 开关量输入 | IN01..IN06（PA12、PA11、PC8~PC6、PB15） | GPIO 输入 | `bsp_io.h` / `bsp_io.c` |

## 目录结构

```
Interface_Board/
├── CMakeLists.txt              # 顶层构建入口：组合 libraries / drivers / bsp / applications
├── CMakePresets.json           # default(Debug) / release 构建预设
├── rtconfig.h                  # RT-Thread 功能裁剪配置
├── cmsis-dap.cfg               # OpenOCD CMSIS-DAP 调试配置
├── GD32F4xx.svd                # 调试用 SVD 文件
├── cmake/
│   └── toolchain_arm_gcc.cmake # Cortex-M4 交叉编译工具链
├── libraries/
│   ├── CMakeLists.txt          # gd32f4xx_hal 与 rtthread 构建目标
│   ├── config/gd32f4xx_libopt.h
│   ├── GD32F4xx_Firmware_Library/
│   └── rt-thread/              # RT-Thread 5.0.1 源码
├── drivers/                    # 可复用外设芯片驱动（与板卡解耦）
│   ├── at24c02/                # AT24C02 EEPROM
│   ├── tca9535/                # TCA9535WR 16 位 IO 扩展
│   ├── tm1640/                 # TM1640 数码管驱动芯片
│   └── seg7/                   # 七段字库与多位数码管面板
├── bsp/
│   ├── CMakeLists.txt
│   ├── include/                # 对外 BSP API
│   │   ├── board_config.h      # 引脚、时钟、板卡参数集中配置（公共）
│   │   ├── bsp.h
│   │   ├── bsp_led.h
│   │   ├── bsp_io.h            # O01~O12 / IN01~IN06
│   │   └── bsp_ext_input.h     # 2xTCA9535 32 位扩展输入
│   └── gd32f425/               # GD32F425 板级/芯片级实现
│       ├── board.c / board.h   # RT-Thread 板级初始化、SysTick、堆配置
│       ├── bsp_delay.c         # DWT 微秒延时，实现 rt_hw_us_delay()
│       ├── bsp_io.c            # 本地 GPIO 输出/输入
│       ├── bsp_ext_input.c     # 两片 TCA9535 组合为 32 位输入
│       ├── drv_usart.c/.h      # RT-Thread 串口驱动（uart0~uart3）
│       ├── drv_soft_i2c.c/.h   # RT-Thread 软件 I2C 总线（i2c1/i2c2）
│       ├── drv_gpio.c/.h       # RT-Thread PIN 驱动
│       ├── bsp_led.c           # 板级 LED 抽象实现
│       ├── startup_gd32f4xx.s  # 启动文件（GCC）
│       └── linker_scripts/gd32f425.ld
├── applications/               # 应用层
│   ├── CMakeLists.txt
│   ├── main.c                  # LED 线程、示例 MSH 命令
│   ├── app_hw.c/.h             # 硬件模块初始化与 hw 诊断命令
│   ├── app_display.c/.h        # 12 位数码管面板应用模块
│   └── app_storage.c/.h        # EEPROM 存储应用模块
└── .vscode/                    # 构建任务与 Cortex-Debug 调试配置
```

## 分层关系

```
applications/  业务逻辑、线程、协议、MSH 命令、板级模块装配
      ▼
drivers/       外挂芯片驱动（AT24C02 / TCA9535 / TM1640 / 七段面板）
      ▼
bsp/include/   稳定的板级抽象接口与板级配置
      ▼
bsp/gd32f425/  板级初始化、引脚配置、MCU 外设/总线驱动
      ▼
rt-thread/ + libraries/GD32F4xx_Firmware_Library/
```

移植到新板卡时，主要修改 `bsp/include/board_config.h`、`bsp/gd32f425/` 下的板级文件和 `rtconfig.h`；外挂芯片驱动位于 `drivers/`，与具体板卡解耦。

## 构建与调试

### 命令行（在 VS Code 默认终端或普通 PowerShell 中）

```powershell
cmake --preset default
cmake --build --preset default
```

Release 构建：

```powershell
cmake --preset release
cmake --build --preset release
```

产物位于 `build/`：

- `interface_board.elf` / `interface_board.bin` / `interface_board.hex`
- `interface_board.map`（内存与符号映射）
- `compile_commands.json`（供 VS Code 代码补全使用）

### 烧录

```sh
./flash              # MSYS2 / mingw64 zsh / bash（首次执行 chmod +x flash）
# 或
zsh ./flash
```

```powershell
.\flash.cmd          # PowerShell / CMD 通用
# 或
.\flash.ps1          # PowerShell 脚本
```

### VS Code

- `Ctrl+Shift+B` 运行默认构建任务 `CMake: build`
- 任务面板中可选择 `CMake: rebuild`、`CMake: build release`、`Flash: OpenOCD`
- `F5` 使用 Cortex-Debug + OpenOCD（CMSIS-DAP）调试，需安装 Cortex-Debug 扩展与 OpenOCD
- 本工程在 `.vscode/settings.json` 中把 Windows 工作区默认终端设为 PowerShell，确保 VS Code 任务在默认终端中正常执行（MSYS2 默认 profile 无法正确接收任务参数）

## 板级配置（移植指南）

### 1. 引脚与板卡参数

集中在 `bsp/include/board_config.h`：

```c
#define BSP_BOARD_NAME              "Interface_Board"
#define BSP_HXTAL_HZ                8000000U
#define BSP_SRAM_SIZE_KB            192U
#define BSP_CONSOLE_UART_INDEX      0
#define BSP_LED0_PORT               C      /* LED 接 PC13 */
#define BSP_LED0_PIN                13
#define BSP_LED0_ACTIVE_LEVEL       0      /* 0 = 低电平点亮，按硬件实际电路修改 */
```

串口、I2C、TM1640、O01~O12、IN01~IN06 的引脚及外挂器件地址也都集中在该文件中。

### 2. 系统时钟

- `libraries/CMakeLists.txt` 中通过 `HXTAL_VALUE=8000000U` 指定外部晶振频率。
- `libraries/GD32F4xx_Firmware_Library/CMSIS/GD/GD32F4xx/Source/system_gd32f4xx.c`
  中当前启用 `__SYSTEM_CLOCK_200M_PLL_8M_HXTAL`（200MHz）。如需更换主频或晶振，修改该文件中对应的一行宏定义，并同步修改 `BSP_HXTAL_HZ` / `HXTAL_VALUE`。

### 3. 存储器映射

`bsp/gd32f425/linker_scripts/gd32f425.ld`：

- Flash：`0x08000000`，512KB
- RAM：`0x20000000`，192KB
- RT-Thread 堆：从 `__bss_end` 到 `0x20030000`
- 系统栈：`0x400` 字节

更换芯片或板卡时修改该链接脚本。

### 4. 串口

- 控制台：`uart0`（USART0），PA9(TX)/PA10(RX)，115200 8N1
- 外部串口：`uart1`（USART1，PA2/PA3）、`uart2`（USART2，PC10/PC11）、`uart3`（UART3，PA0/PA1），默认均为 9600 8N1
- 修改引脚/外设：编辑 `bsp/gd32f425/drv_usart.c` 中的 `uart_obj` 表
- 修改控制台设备名：修改 `rtconfig.h` 中的 `RT_CONSOLE_DEVICE_NAME`
- 使用方式：通过 RT-Thread 设备 API `rt_device_find("uart1")` 等打开并收发

### 5. I2C 与板载器件

- 软件 I2C 总线：`i2c1`（PB10/PB11）、`i2c2`（PA8/PC9）
- EEPROM：`at24c02` 驱动挂接 `i2c2`，地址 `0x50`；应用封装见 `applications/app_storage.h`
- IO 扩展：两片 `tca9535` 挂接 `i2c1`，地址 `0x20`/`0x21`，由 `bsp_ext_input_read()` 组合为 32 位输入（chip0 低 16 位，chip1 高 16 位）
- 数码管：`tm1640` + `seg7` 面板驱动；应用封装见 `applications/app_display.h`
- 本地开关量：`bsp_do_write()` / `bsp_do_read()`（O01~O12）、`bsp_di_read()`（IN01~IN06）
- `applications/app_hw.c` 在 `main()` 中统一初始化上述模块，并提供 `hw` MSH 命令查看 DI、扩展输入及显示/EEPROM 状态

### 6. 扩展外设驱动

GD32F4xx 标准外设库的全部源文件已编入 `gd32f4xx_hal` 静态库（链接时由 `--gc-sections` 自动裁剪未使用代码）：

1. MCU 外设/总线驱动放在 `bsp/gd32f425/`，加入 `bsp/gd32f425/CMakeLists.txt`
2. 外挂芯片驱动放在 `drivers/<module>/`，加入 `drivers/CMakeLists.txt`
3. 在 `rtconfig.h` 中打开对应 RT-Thread 框架宏，并在 `libraries/CMakeLists.txt` 的 `RTT_SOURCES` 中添加对应 RT-Thread 组件源文件
4. 对外接口放在 `bsp/include/` 或各驱动目录头文件，避免应用层直接访问 GD32 寄存器

> `bsp` 和 `rtthread` 均使用 CMake `OBJECT` 库，确保 `INIT_BOARD_EXPORT` / `INIT_APP_EXPORT` 等自动初始化段不会因静态库按需链接而被裁剪。

## 应用开发

- 应用代码位于 `applications/`，新增 `.c` 文件后加入 `applications/CMakeLists.txt` 的 `target_sources`
- 应用线程示例见 `applications/main.c` 中的 `led_thread_entry`
- Finsh/MSH 命令示例：

```c
static int led(int argc, char **argv)
{
    bsp_led_toggle();
    return 0;
}
MSH_CMD_EXPORT(led, toggle the status LED);
```

复位后在串口终端输入 `led` 即可翻转 LED，输入 `help` 查看可用命令。

## 硬件测试命令（MSH）

串口控制台：USART0，115200 8N1。系统启动后输入 `hw` 可查看 DI、TCA9535 扩展输入以及显示/EEPROM 状态。

### EEPROM（AT24C02，i2c2，0x50）

```text
eeprom test              # 在 0xF0 写入 16 字节（跨 2 页）并读回校验
eeprom test 0x40         # 指定起始地址
eeprom write 0x00 hello  # 从 0x00 写入字符串 "hello"
eeprom read 0x00 5       # 从 0x00 读取 5 字节（十六进制显示）
```

### 数码管（TM1640，PB6/PB7，12 位共阴）

```text
seg 123456789012         # 显示 12 位数字/支持字符
seg all                  # 全亮自检（检查接线、供电、亮度）
seg off                  # 全灭
seg bright 5             # 亮度 0..7
```

### 485 通信（uart1=PA2/PA3，uart2=PC10/PC11，uart3=PA0/PA1，9600 8N1）

将 USB-RS485 适配器接到对应 485 接口（A/B），串口助手设为 9600 8N1：

```text
rs485 send 1 hello 123   # 从 uart1 发送 "hello 123\r\n"，PC 端应收到
rs485 recv 1 3000        # 从 uart1 接收 3 秒并打印十六进制数据；PC 端发送数据即可看到
rs485 send 2 test        # uart2 测试
rs485 recv 3 1000        # uart3 接收 1 秒
```

> 若板卡 485 为硬件自动收发方向，无需额外控制；若实际有 DE/RE 控制脚，请在 `bsp/include/board_config.h` 补充并在发送前后控制。

### 开关量输入/输出

```text
io in                    # 读取 IN01~IN06 电平
io exp                   # 读取 2 片 TCA9535 组成的 32 位扩展输入
io out 1 1               # O01 输出高电平
io out 1 0               # O01 输出低电平（1~12 对应 O01~O12）
io read                  # 回读 O01~O12 输出电平
```

## Git 版本管理

- 主分支：`main`，保持随时可编译、可烧录的稳定版本
- 开发分支：`dev`，日常功能开发在 `dev` 上进行
- 开发验证通过后再合并到 `main`，重大节点打 tag（如 `v0.1.0`、`v0.2.0`）

常用流程：

```sh
git switch dev
git add .
git commit -m "feat: xxx"
# 编译 / 烧录 / 测试通过后
git switch main
git merge --no-ff dev
git tag -a v0.2.0 -m "release v0.2.0"
```

## 已包含/未包含的 RT-Thread 组件

已启用：Kernel、IPC（信号量/互斥量/事件/邮箱/消息队列）、小内存管理堆、Finsh/MSH、Serial(v1)、PIN、I2C（软件位操作）、newlib 适配、System Workqueue。

未启用（需要时在 `rtconfig.h` 打开并补充 `libraries/CMakeLists.txt` 源文件）：DFS、POSIX、CAN/SPI/ADC/PWM/WDT 等设备框架、网络协议栈。
