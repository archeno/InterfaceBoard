#ifndef BSP_H__
#define BSP_H__

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

const char *bsp_get_name(void);
uint32_t bsp_get_system_clock_hz(void);

#ifdef __cplusplus
}
#endif

#endif /* BSP_H__ */
