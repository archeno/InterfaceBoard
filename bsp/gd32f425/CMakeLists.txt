set(BSP_DIR ${CMAKE_CURRENT_SOURCE_DIR})
set(BSP_INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../include)

# 启动文件必须直接参与最终链接，不能放在静态库中
add_library(bsp_startup OBJECT
    startup_gd32f4xx.s
)

target_include_directories(bsp_startup PRIVATE
    ${BSP_DIR}
    ${BSP_INCLUDE_DIR}
)

# 使用 OBJECT 库，确保驱动中的 INIT_BOARD_EXPORT 段完整保留
add_library(bsp OBJECT
    board.c
    bsp_delay.c
    bsp_io.c
    bsp_ext_input.c
    drv_usart.c
    drv_gpio.c
    drv_soft_i2c.c
    bsp_led.c
)

target_include_directories(bsp
    PUBLIC  ${BSP_INCLUDE_DIR} ${BSP_DIR}
)

target_link_libraries(bsp PUBLIC rtthread gd32f4xx_hal drivers)
target_compile_options(bsp PRIVATE -Wall)
