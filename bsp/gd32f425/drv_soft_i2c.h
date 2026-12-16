#ifndef DRV_SOFT_I2C_H__
#define DRV_SOFT_I2C_H__

#include <rtthread.h>
#include <rtdevice.h>

#ifdef __cplusplus
extern "C" {
#endif

struct gd32_soft_i2c_config
{
    rt_base_t scl;
    rt_base_t sda;
    const char *bus_name;
};

struct gd32_soft_i2c
{
    struct rt_i2c_bit_ops ops;
    struct rt_i2c_bus_device bus;
};

int rt_hw_i2c_init(void);

#ifdef __cplusplus
}
#endif

#endif /* DRV_SOFT_I2C_H__ */
