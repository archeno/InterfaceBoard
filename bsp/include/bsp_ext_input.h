#ifndef BSP_EXT_INPUT_H__
#define BSP_EXT_INPUT_H__

#include <rtthread.h>

#ifdef __cplusplus
extern "C" {
#endif

rt_err_t bsp_ext_input_init(void);
rt_bool_t bsp_ext_input_is_ready(void);
rt_err_t bsp_ext_input_read(rt_uint32_t *value);
rt_err_t bsp_ext_input_read_chip(rt_uint8_t chip, rt_uint16_t *value);

#ifdef __cplusplus
}
#endif

#endif /* BSP_EXT_INPUT_H__ */
