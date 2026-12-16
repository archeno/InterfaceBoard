#ifndef APP_STORAGE_H__
#define APP_STORAGE_H__

#include <rtthread.h>

#ifdef __cplusplus
extern "C" {
#endif

rt_err_t app_storage_init(void);
rt_err_t app_storage_read(rt_uint16_t mem_addr, void *buf, rt_size_t len);
rt_err_t app_storage_write(rt_uint16_t mem_addr, const void *buf, rt_size_t len);

#ifdef __cplusplus
}
#endif

#endif /* APP_STORAGE_H__ */
