# cmake

- `toolchain_arm_gcc.cmake`：arm-none-eabi-gcc + Cortex-M4 hard-float 工具链配置。
- 顶层 `CMakeLists.txt` 负责组合 `libraries`（RT-Thread + GD32 固件库）、`bsp` 与 `applications`。
