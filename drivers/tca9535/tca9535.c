#include "tca9535.h"

static rt_err_t tca9535_read_regs(tca9535_t *dev, rt_uint8_t reg, rt_uint8_t *buf, rt_size_t len)
{
    struct rt_i2c_msg msgs[2];

    msgs[0].addr = dev->addr;
    msgs[0].flags = RT_I2C_WR;
    msgs[0].buf = &reg;
    msgs[0].len = 1U;

    msgs[1].addr = dev->addr;
    msgs[1].flags = RT_I2C_RD;
    msgs[1].buf = buf;
    msgs[1].len = (rt_uint16_t)len;

    return (rt_i2c_transfer(dev->bus, msgs, 2) == 2) ? RT_EOK : -RT_EIO;
}

static rt_err_t tca9535_write_regs(tca9535_t *dev, rt_uint8_t reg, const rt_uint8_t *buf, rt_size_t len)
{
    rt_uint8_t pkt[4];
    struct rt_i2c_msg msg;

    if ((len == 0U) || (len > (sizeof(pkt) - 1U)))
    {
        return -RT_EINVAL;
    }

    pkt[0] = reg;
    for (rt_size_t i = 0; i < len; i++)
    {
        pkt[i + 1U] = buf[i];
    }

    msg.addr = dev->addr;
    msg.flags = RT_I2C_WR;
    msg.buf = pkt;
    msg.len = (rt_uint16_t)(len + 1U);

    return (rt_i2c_transfer(dev->bus, &msg, 1) == 1) ? RT_EOK : -RT_EIO;
}

rt_err_t tca9535_init(tca9535_t *dev, const char *bus_name, rt_uint16_t addr)
{
    if ((dev == RT_NULL) || (bus_name == RT_NULL))
    {
        return -RT_EINVAL;
    }

    dev->bus = rt_i2c_bus_device_find(bus_name);
    if (dev->bus == RT_NULL)
    {
        return -RT_EIO;
    }

    dev->addr = addr;
    return RT_EOK;
}

rt_err_t tca9535_read_reg(tca9535_t *dev, rt_uint8_t reg, rt_uint8_t *val)
{
    if ((dev == RT_NULL) || (dev->bus == RT_NULL) || (val == RT_NULL))
    {
        return -RT_EINVAL;
    }
    return tca9535_read_regs(dev, reg, val, 1U);
}

rt_err_t tca9535_write_reg(tca9535_t *dev, rt_uint8_t reg, rt_uint8_t val)
{
    if ((dev == RT_NULL) || (dev->bus == RT_NULL))
    {
        return -RT_EINVAL;
    }
    return tca9535_write_regs(dev, reg, &val, 1U);
}

rt_err_t tca9535_read_port(tca9535_t *dev, tca9535_port_t port, rt_uint8_t *val)
{
    if ((port != TCA9535_PORT0) && (port != TCA9535_PORT1))
    {
        return -RT_EINVAL;
    }
    return tca9535_read_reg(dev, (port == TCA9535_PORT0) ? TCA9535_REG_INPUT0 : TCA9535_REG_INPUT1, val);
}

rt_err_t tca9535_write_port(tca9535_t *dev, tca9535_port_t port, rt_uint8_t val)
{
    if ((port != TCA9535_PORT0) && (port != TCA9535_PORT1))
    {
        return -RT_EINVAL;
    }
    return tca9535_write_reg(dev, (port == TCA9535_PORT0) ? TCA9535_REG_OUTPUT0 : TCA9535_REG_OUTPUT1, val);
}

rt_err_t tca9535_read_ports(tca9535_t *dev, rt_uint16_t *val)
{
    rt_uint8_t buf[2];

    if ((dev == RT_NULL) || (dev->bus == RT_NULL) || (val == RT_NULL))
    {
        return -RT_EINVAL;
    }
    if (tca9535_read_regs(dev, TCA9535_REG_INPUT0, buf, 2U) != RT_EOK)
    {
        return -RT_EIO;
    }

    *val = (rt_uint16_t)buf[0] | ((rt_uint16_t)buf[1] << 8);
    return RT_EOK;
}

rt_err_t tca9535_write_ports(tca9535_t *dev, rt_uint16_t val)
{
    rt_uint8_t buf[2];

    if ((dev == RT_NULL) || (dev->bus == RT_NULL))
    {
        return -RT_EINVAL;
    }

    buf[0] = (rt_uint8_t)(val & 0xFFU);
    buf[1] = (rt_uint8_t)(val >> 8);
    return tca9535_write_regs(dev, TCA9535_REG_OUTPUT0, buf, 2U);
}

rt_err_t tca9535_set_direction(tca9535_t *dev, rt_uint16_t dir_mask)
{
    rt_uint8_t buf[2];

    if ((dev == RT_NULL) || (dev->bus == RT_NULL))
    {
        return -RT_EINVAL;
    }

    buf[0] = (rt_uint8_t)(dir_mask & 0xFFU);
    buf[1] = (rt_uint8_t)(dir_mask >> 8);
    return tca9535_write_regs(dev, TCA9535_REG_CONFIG0, buf, 2U);
}

rt_err_t tca9535_get_direction(tca9535_t *dev, rt_uint16_t *dir_mask)
{
    rt_uint8_t buf[2];

    if ((dev == RT_NULL) || (dev->bus == RT_NULL) || (dir_mask == RT_NULL))
    {
        return -RT_EINVAL;
    }
    if (tca9535_read_regs(dev, TCA9535_REG_CONFIG0, buf, 2U) != RT_EOK)
    {
        return -RT_EIO;
    }

    *dir_mask = (rt_uint16_t)buf[0] | ((rt_uint16_t)buf[1] << 8);
    return RT_EOK;
}

rt_err_t tca9535_set_polarity(tca9535_t *dev, rt_uint16_t polarity_mask)
{
    rt_uint8_t buf[2];

    if ((dev == RT_NULL) || (dev->bus == RT_NULL))
    {
        return -RT_EINVAL;
    }

    buf[0] = (rt_uint8_t)(polarity_mask & 0xFFU);
    buf[1] = (rt_uint8_t)(polarity_mask >> 8);
    return tca9535_write_regs(dev, TCA9535_REG_POLARITY0, buf, 2U);
}

rt_err_t tca9535_read_pin(tca9535_t *dev, tca9535_port_t port, rt_uint8_t bit, rt_uint8_t *val)
{
    rt_uint8_t reg;

    if ((dev == RT_NULL) || (dev->bus == RT_NULL) || (val == RT_NULL) || (bit > 7U))
    {
        return -RT_EINVAL;
    }
    if ((port != TCA9535_PORT0) && (port != TCA9535_PORT1))
    {
        return -RT_EINVAL;
    }

    if (tca9535_read_port(dev, port, &reg) != RT_EOK)
    {
        return -RT_EIO;
    }

    *val = (reg >> bit) & 0x01U;
    return RT_EOK;
}
