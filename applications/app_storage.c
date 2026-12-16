#include "app_storage.h"
#include "board_config.h"
#include "at24c02.h"

static at24c02_t s_eeprom;
static rt_bool_t s_inited = RT_FALSE;

rt_err_t app_storage_init(void)
{
    rt_err_t ret = at24c02_init(&s_eeprom, BSP_AT24C02_BUS_NAME, BSP_AT24C02_ADDR);

    s_inited = (ret == RT_EOK) ? RT_TRUE : RT_FALSE;
    return ret;
}

rt_err_t app_storage_read(rt_uint16_t mem_addr, void *buf, rt_size_t len)
{
    if (s_inited != RT_TRUE)
    {
        return -RT_EINVAL;
    }
    return at24c02_read(&s_eeprom, mem_addr, buf, len);
}

rt_err_t app_storage_write(rt_uint16_t mem_addr, const void *buf, rt_size_t len)
{
    if (s_inited != RT_TRUE)
    {
        return -RT_EINVAL;
    }
    return at24c02_write(&s_eeprom, mem_addr, buf, len);
}
