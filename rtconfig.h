#ifndef RT_CONFIG_H__
#define RT_CONFIG_H__

/* RT-Thread Kernel */

#define RT_NAME_MAX                   16
#define RT_ALIGN_SIZE                 8
#define RT_THREAD_PRIORITY_32         1
#define RT_THREAD_PRIORITY_MAX        32
#define RT_TICK_PER_SECOND            1000
#define RT_USING_OVERFLOW_CHECK       1
#define RT_USING_HOOK                 1
#define RT_HOOK_USING_FUNC_PTR        1
#define RT_USING_IDLE_HOOK            1
#define RT_IDLE_HOOK_LIST_SIZE        4
#define IDLE_THREAD_STACK_SIZE        256

#define RT_USING_DEBUG                1
#define RT_DEBUGING_COLOR             1
#define RT_DEBUGING_CONTEXT           1
/* Inter-Thread communication */

#define RT_USING_SEMAPHORE            1
#define RT_USING_MUTEX                1
#define RT_USING_EVENT                1
#define RT_USING_MAILBOX              1
#define RT_USING_MESSAGEQUEUE         1
/* Memory Management */

#define RT_USING_MEMPOOL              1
#define RT_USING_SMALL_MEM            1
#define RT_USING_SMALL_MEM_AS_HEAP    1
#define RT_USING_HEAP                 1
/* Kernel Device Object */

#define RT_USING_DEVICE               1
#define RT_USING_CONSOLE              1
#define RT_CONSOLEBUF_SIZE            256
#define RT_CONSOLE_DEVICE_NAME        "uart0"
#define RT_VER_NUM                    0x50001

/* RT-Thread Components */

#define RT_USING_COMPONENTS_INIT      1
#define RT_USING_USER_MAIN            1
#define RT_MAIN_THREAD_STACK_SIZE     2048
#define RT_MAIN_THREAD_PRIORITY       10
#define RT_USING_MSH                  1
#define RT_USING_FINSH                1
#define FINSH_USING_MSH               1
#define FINSH_THREAD_NAME             "tshell"
#define FINSH_THREAD_PRIORITY         20
#define FINSH_THREAD_STACK_SIZE       4096
#define FINSH_USING_HISTORY           1
#define FINSH_HISTORY_LINES           5
#define FINSH_USING_SYMTAB            1
#define FINSH_CMD_SIZE                80
#define MSH_USING_BUILT_IN_COMMANDS   1
#define FINSH_USING_DESCRIPTION       1
#define FINSH_ARG_MAX                 10

/* Device Drivers */

#define RT_USING_DEVICE_IPC           1
#define RT_UNAMED_PIPE_NUMBER         64
#define RT_USING_SYSTEM_WORKQUEUE     1
#define RT_SYSTEM_WORKQUEUE_STACKSIZE 2048
#define RT_SYSTEM_WORKQUEUE_PRIORITY  23
#define RT_USING_SERIAL               1
#define RT_USING_SERIAL_V1            1
#define RT_SERIAL_RB_BUFSZ            64
#define RT_USING_PIN                  1
#define RT_USING_I2C                  1
#define RT_USING_I2C_BITOPS           1
/* C/C++ and POSIX layer */

#define RT_USING_LIBC                 1
#define RT_USING_NEWLIBC              1
#define RT_LIBC_USING_LIGHT_TZ_DST    1
#define RT_LIBC_TZ_DEFAULT_HOUR       8
#define RT_LIBC_TZ_DEFAULT_MIN        0
#define RT_LIBC_TZ_DEFAULT_SEC        0

/* Hardware Drivers Config */

#define SOC_SERIES_GD32F4xx           1
#define SOC_GD32F425                  1
#define BSP_USING_GPIO                1
#define BSP_USING_UART                1
#define BSP_USING_UART0               1
#define BSP_USING_UART1               1
#define BSP_USING_UART2               1
#define BSP_USING_UART3               1
#define BSP_USING_I2C1                1
#define BSP_USING_I2C2                1
#endif
