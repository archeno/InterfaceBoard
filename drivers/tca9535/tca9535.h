#ifndef TCA9535_H__
#define TCA9535_H__

#include <rtthread.h>
#include <rtdevice.h>

#ifdef __cplusplus
extern "C" {
#endif

#define TCA9535_ADDR_BASE           0x20U

#define TCA9535_REG_INPUT0          0x00U
#define TCA9535_REG_INPUT1          0x01U
#define TCA9535_REG_OUTPUT0         0x02U
#define TCA9535_REG_OUTPUT1         0x03U
#define TCA9535_REG_POLARITY0       0x04U
#define TCA9535_REG_POLARITY1       0x05U
#define TCA9535_REG_CONFIG0         0x06U
#define TCA9535_REG_CONFIG1         0x07U

typedef enum
{
    TCA9535_PORT0 = 0,
    TCA9535_PORT1 = 1
} tca9535_port_t;

typedef struct
{
    struct rt_i2c_bus_device *bus;
    rt_uint16_t addr;
} tca9535_t;

rt_err_t tca9535_init(tca9535_t *dev, const char *bus_name, rt_uint16_t addr);
rt_err_t tca9535_read_reg(tca9535_t *dev, rt_uint8_t reg, rt_uint8_t *val);
rt_err_t tca9535_write_reg(tca9535_t *dev, rt_uint8_t reg, rt_uint8_t val);
rt_err_t tca9535_read_port(tca9535_t *dev, tca9535_port_t port, rt_uint8_t *val);
rt_err_t tca9535_write_port(tca9535_t *dev, tca9535_port_t port, rt_uint8_t val);
rt_err_t tca9535_read_ports(tca9535_t *dev, rt_uint16_t *val);
rt_err_t tca9535_write_ports(tca9535_t *dev, rt_uint16_t val);
rt_err_t tca9535_set_direction(tca9535_t *dev, rt_uint16_t dir_mask);
rt_err_t tca9535_get_direction(tca9535_t *dev, rt_uint16_t *dir_mask);
rt_err_t tca9535_set_polarity(tca9535_t *dev, rt_uint16_t polarity_mask);
rt_err_t tca9535_read_pin(tca9535_t *dev, tca9535_port_t port, rt_uint8_t bit,
                          rt_uint8_t *val);

#ifdef __cplusplus
}
#endif

#endif /* TCA9535_H__ */
