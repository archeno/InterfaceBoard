#ifndef BSP_LED_H__
#define BSP_LED_H__

#include <rtthread.h>

#ifdef __cplusplus
extern "C" {
#endif

rt_err_t bsp_led_init(void);
void bsp_led_on(void);
void bsp_led_off(void);
void bsp_led_toggle(void);
rt_base_t bsp_led_get(void);

#ifdef __cplusplus
}
#endif

#endif /* BSP_LED_H__ */
