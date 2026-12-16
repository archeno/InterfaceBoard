#ifndef AT24C02_H__
#define AT24C02_H__

#include <rtthread.h>
#include <rtdevice.h>

#ifdef __cplusplus
extern "C" {
#endif

#define AT24C02_SIZE_BYTES      256U
#define AT24C02_PAGE_SIZE       8U
#define AT24C02_DEFAULT_ADDR    0x50U

typedef struct
{
    struct rt_i2c_bus_device *bus;
    rt_uint16_t addr;
    rt_uint32_t write_delay_ms;
} at24c02_t;

rt_err_t at24c02_init(at24c02_t *dev, const char *bus_name, rt_uint16_t addr);
rt_err_t at24c02_read(at24c02_t *dev, rt_uint16_t mem_addr, void *buf, rt_size_t len);
rt_err_t at24c02_write(at24c02_t *dev, rt_uint16_t mem_addr, const void *buf, rt_size_t len);

#ifdef __cplusplus
}
#endif

#endif /* AT24C02_H__ */
