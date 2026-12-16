#ifndef BSP_IO_H__
#define BSP_IO_H__

#include <rtthread.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum
{
    BSP_DO_O01 = 0,
    BSP_DO_O02,
    BSP_DO_O03,
    BSP_DO_O04,
    BSP_DO_O05,
    BSP_DO_O06,
    BSP_DO_O07,
    BSP_DO_O08,
    BSP_DO_O09,
    BSP_DO_O10,
    BSP_DO_O11,
    BSP_DO_O12,
    BSP_DO_MAX
} bsp_do_t;

typedef enum
{
    BSP_DI_IN01 = 0,
    BSP_DI_IN02,
    BSP_DI_IN03,
    BSP_DI_IN04,
    BSP_DI_IN05,
    BSP_DI_IN06,
    BSP_DI_MAX
} bsp_di_t;

rt_err_t bsp_io_init(void);
void bsp_do_write(bsp_do_t ch, rt_uint8_t level);
rt_uint8_t bsp_do_read(bsp_do_t ch);
rt_uint8_t bsp_di_read(bsp_di_t ch);

#ifdef __cplusplus
}
#endif

#endif /* BSP_IO_H__ */
