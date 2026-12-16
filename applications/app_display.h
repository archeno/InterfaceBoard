#ifndef APP_DISPLAY_H__
#define APP_DISPLAY_H__

#include <rtthread.h>

#ifdef __cplusplus
extern "C" {
#endif

rt_err_t app_display_init(void);
rt_err_t app_display_show(const char *text);
rt_err_t app_display_clear(void);
rt_err_t app_display_set_brightness(rt_uint8_t level);
rt_err_t app_display_all_on(rt_bool_t enable);

#ifdef __cplusplus
}
#endif

#endif /* APP_DISPLAY_H__ */
