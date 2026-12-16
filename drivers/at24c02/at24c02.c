#include "at24c02.h"
#include <string.h>

static rt_err_t at24c02_write_page(at24c02_t *dev, rt_uint16_t mem_addr,
                                   const rt_uint8_t *data, rt_size_t len)
{
    rt_uint8_t pkt[AT24C02_PAGE_SIZE + 1U];
    struct rt_i2c_msg msg;

    pkt[0] = (rt_uint8_t)mem_addr;
    memcpy(&pkt[1], data, len);

    msg.addr  = dev->addr;
    msg.flags = RT_I2C_WR;
    msg.buf   = pkt;
    msg.len   = (rt_uint16_t)(len + 1U);

    if (rt_i2c_transfer(dev->bus, &msg, 1) != 1)
    {
        return -RT_EIO;
    }

    if (dev->write_delay_ms != 0U)
    {
        rt_thread_mdelay(dev->write_delay_ms);
    }
    return RT_EOK;
}

rt_err_t at24c02_init(at24c02_t *dev, const char *bus_name, rt_uint16_t addr)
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
    dev->write_delay_ms = 6U;
    return RT_EOK;
}

rt_err_t at24c02_read(at24c02_t *dev, rt_uint16_t mem_addr, void *buf, rt_size_t len)
{
    struct rt_i2c_msg msgs[2];
    rt_uint8_t addr_byte;

    if ((dev == RT_NULL) || (dev->bus == RT_NULL) || (buf == RT_NULL) || (len == 0U))
    {
        return -RT_EINVAL;
    }
    if (((rt_uint32_t)mem_addr + (rt_uint32_t)len) > AT24C02_SIZE_BYTES)
    {
        return -RT_EINVAL;
    }

    addr_byte = (rt_uint8_t)mem_addr;

    msgs[0].addr  = dev->addr;
    msgs[0].flags = RT_I2C_WR;
    msgs[0].buf   = &addr_byte;
    msgs[0].len   = 1U;

    msgs[1].addr  = dev->addr;
    msgs[1].flags = RT_I2C_RD;
    msgs[1].buf   = (rt_uint8_t *)buf;
    msgs[1].len   = (rt_uint16_t)len;

    return (rt_i2c_transfer(dev->bus, msgs, 2) == 2) ? RT_EOK : -RT_EIO;
}

rt_err_t at24c02_write(at24c02_t *dev, rt_uint16_t mem_addr, const void *buf, rt_size_t len)
{
    const rt_uint8_t *data = (const rt_uint8_t *)buf;

    if ((dev == RT_NULL) || (dev->bus == RT_NULL) || (buf == RT_NULL) || (len == 0U))
    {
        return -RT_EINVAL;
    }
    if (((rt_uint32_t)mem_addr + (rt_uint32_t)len) > AT24C02_SIZE_BYTES)
    {
        return -RT_EINVAL;
    }

    while (len > 0U)
    {
        rt_size_t page_room = AT24C02_PAGE_SIZE - (mem_addr % AT24C02_PAGE_SIZE);
        rt_size_t chunk = (len < page_room) ? len : page_room;
        rt_err_t ret = at24c02_write_page(dev, mem_addr, data, chunk);

        if (ret != RT_EOK)
        {
            return ret;
        }

        mem_addr = (rt_uint16_t)(mem_addr + chunk);
        data += chunk;
        len -= chunk;
    }

    return RT_EOK;
}
