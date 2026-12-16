# ---------------------------------------------------------------------------
# GD32F4xx Firmware Library (CMSIS + standard peripheral drivers)
# ---------------------------------------------------------------------------

set(GD32_DIR ${CMAKE_CURRENT_SOURCE_DIR}/GD32F4xx_Firmware_Library)
set(GD32_PERIPH_DIR ${GD32_DIR}/GD32F4xx_standard_peripheral)
set(GD32_CMSIS_DIR ${GD32_DIR}/CMSIS)
set(GD32_DEVICE_DIR ${GD32_CMSIS_DIR}/GD/GD32F4xx)

file(GLOB GD32_PERIPH_SOURCES CONFIGURE_DEPENDS ${GD32_PERIPH_DIR}/Source/*.c)

add_library(gd32f4xx_hal STATIC
    ${GD32_DEVICE_DIR}/Source/system_gd32f4xx.c
    ${GD32_PERIPH_SOURCES}
)

target_include_directories(gd32f4xx_hal PUBLIC
    ${GD32_PERIPH_DIR}/Include
    ${GD32_DEVICE_DIR}/Include
    ${GD32_CMSIS_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/config
)

# 8MHz HXTAL on Interface_Board (see bsp/gd32f425/board_config.h)
target_compile_definitions(gd32f4xx_hal PUBLIC
    GD32F425
    USE_STDPERIPH_DRIVER
    HXTAL_VALUE=8000000U
)

# ---------------------------------------------------------------------------
# RT-Thread 5.0.1 kernel and selected components
# ---------------------------------------------------------------------------

set(RTT_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../rt-thread)

set(RTT_SOURCES
    ${RTT_DIR}/src/clock.c
    ${RTT_DIR}/src/components.c
    ${RTT_DIR}/src/idle.c
    ${RTT_DIR}/src/ipc.c
    ${RTT_DIR}/src/irq.c
    ${RTT_DIR}/src/kservice.c
    ${RTT_DIR}/src/mem.c
    ${RTT_DIR}/src/mempool.c
    ${RTT_DIR}/src/object.c
    ${RTT_DIR}/src/scheduler_up.c
    ${RTT_DIR}/src/thread.c
    ${RTT_DIR}/src/timer.c
    ${RTT_DIR}/libcpu/arm/common/div0.c
    ${RTT_DIR}/libcpu/arm/common/showmem.c
    ${RTT_DIR}/libcpu/arm/cortex-m4/context_gcc.S
    ${RTT_DIR}/libcpu/arm/cortex-m4/cpuport.c
    ${RTT_DIR}/components/finsh/cmd.c
    ${RTT_DIR}/components/finsh/msh.c
    ${RTT_DIR}/components/finsh/msh_parse.c
    ${RTT_DIR}/components/finsh/shell.c
    ${RTT_DIR}/components/drivers/core/device.c
    ${RTT_DIR}/components/drivers/i2c/i2c_core.c
    ${RTT_DIR}/components/drivers/i2c/i2c_dev.c
    ${RTT_DIR}/components/drivers/i2c/i2c-bit-ops.c
    ${RTT_DIR}/components/drivers/ipc/completion.c
    ${RTT_DIR}/components/drivers/ipc/dataqueue.c
    ${RTT_DIR}/components/drivers/ipc/pipe.c
    ${RTT_DIR}/components/drivers/ipc/ringblk_buf.c
    ${RTT_DIR}/components/drivers/ipc/ringbuffer.c
    ${RTT_DIR}/components/drivers/ipc/waitqueue.c
    ${RTT_DIR}/components/drivers/ipc/workqueue.c
    ${RTT_DIR}/components/drivers/misc/pin.c
    ${RTT_DIR}/components/drivers/serial/serial.c
    ${RTT_DIR}/components/libc/compilers/common/cctype.c
    ${RTT_DIR}/components/libc/compilers/common/cstdlib.c
    ${RTT_DIR}/components/libc/compilers/common/cstring.c
    ${RTT_DIR}/components/libc/compilers/common/ctime.c
    ${RTT_DIR}/components/libc/compilers/common/cunistd.c
    ${RTT_DIR}/components/libc/compilers/common/cwchar.c
    ${RTT_DIR}/components/libc/compilers/newlib/syscalls.c
)

# 使用 OBJECT 库，确保 INIT_BOARD_EXPORT 等自动初始化段不会被静态库裁剪
add_library(rtthread OBJECT ${RTT_SOURCES})

target_include_directories(rtthread PUBLIC
    ${RTT_DIR}/include
    ${RTT_DIR}/libcpu/arm/common
    ${RTT_DIR}/libcpu/arm/cortex-m4
    ${RTT_DIR}/components/finsh
    ${RTT_DIR}/components/drivers/include
    ${RTT_DIR}/components/libc/compilers/common/include
    ${RTT_DIR}/components/libc/compilers/newlib
    ${RTT_DIR}/components/libc/posix/io/epoll
    ${RTT_DIR}/components/libc/posix/io/eventfd
    ${RTT_DIR}/components/libc/posix/io/poll
    ${RTT_DIR}/components/libc/posix/ipc
    ${CMAKE_CURRENT_SOURCE_DIR}/..          # rtconfig.h
)

target_compile_definitions(rtthread PUBLIC
    __RTTHREAD__
    _POSIX_C_SOURCE=1
)

target_link_libraries(rtthread PUBLIC gd32f4xx_hal)
