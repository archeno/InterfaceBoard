#include "drv_soft_i2c.h"
#include "board.h"

#ifdef RT_USING_I2C

#if !defined(BSP_USING_I2C1) && !defined(BSP_USING_I2C2)
#error "Please define at least one BSP_USING_I2Cx in rtconfig.h"
#endif

static const struct gd32_soft_i2c_config s_i2c_config[] =
{
#ifdef BSP_USING_I2C1
    {
        .scl      = GET_PIN(BSP_I2C1_SCL_PORT, BSP_I2C1_SCL_PIN),
        .sda      = GET_PIN(BSP_I2C1_SDA_PORT, BSP_I2C1_SDA_PIN),
        .bus_name = BSP_I2C1_BUS_NAME,
    },
#endif
#ifdef BSP_USING_I2C2
    {
        .scl      = GET_PIN(BSP_I2C2_SCL_PORT, BSP_I2C2_SCL_PIN),
        .sda      = GET_PIN(BSP_I2C2_SDA_PORT, BSP_I2C2_SDA_PIN),
        .bus_name = BSP_I2C2_BUS_NAME,
    },
#endif
};

static struct gd32_soft_i2c s_i2c_obj[sizeof(s_i2c_config) / sizeof(s_i2c_config[0])];

static void gd32_i2c_gpio_init(const struct gd32_soft_i2c_config *cfg)
{
    rt_pin_mode(cfg->scl, PIN_MODE_OUTPUT_OD);
    rt_pin_mode(cfg->sda, PIN_MODE_OUTPUT_OD);
    rt_pin_write(cfg->scl, PIN_HIGH);
    rt_pin_write(cfg->sda, PIN_HIGH);
}

static void gd32_i2c_set_sda(void *data, rt_int32_t state)
{
    const struct gd32_soft_i2c_config *cfg = (const struct gd32_soft_i2c_config *)data;
    rt_pin_write(cfg->sda, state ? PIN_HIGH : PIN_LOW);
}

static void gd32_i2c_set_scl(void *data, rt_int32_t state)
{
    const struct gd32_soft_i2c_config *cfg = (const struct gd32_soft_i2c_config *)data;
    rt_pin_write(cfg->scl, state ? PIN_HIGH : PIN_LOW);
}

static rt_int32_t gd32_i2c_get_sda(void *data)
{
    const struct gd32_soft_i2c_config *cfg = (const struct gd32_soft_i2c_config *)data;
    return (rt_pin_read(cfg->sda) == PIN_HIGH) ? 1 : 0;
}

static rt_int32_t gd32_i2c_get_scl(void *data)
{
    const struct gd32_soft_i2c_config *cfg = (const struct gd32_soft_i2c_config *)data;
    return (rt_pin_read(cfg->scl) == PIN_HIGH) ? 1 : 0;
}

static void gd32_i2c_delay_us(rt_uint32_t us)
{
    rt_hw_us_delay(us);
}

static void gd32_i2c_bus_recover(const struct gd32_soft_i2c_config *cfg)
{
    rt_uint8_t i;

    if (rt_pin_read(cfg->sda) == PIN_LOW)
    {
        for (i = 0; i < 9; i++)
        {
            rt_pin_write(cfg->scl, PIN_LOW);
            gd32_i2c_delay_us(5);
            rt_pin_write(cfg->scl, PIN_HIGH);
            gd32_i2c_delay_us(5);
        }
    }
    rt_pin_write(cfg->scl, PIN_LOW);
    gd32_i2c_delay_us(5);
    rt_pin_write(cfg->sda, PIN_LOW);
    gd32_i2c_delay_us(5);
    rt_pin_write(cfg->scl, PIN_HIGH);
    gd32_i2c_delay_us(5);
    rt_pin_write(cfg->sda, PIN_HIGH);
    gd32_i2c_delay_us(5);
}

int rt_hw_i2c_init(void)
{
    rt_size_t i;
    rt_size_t obj_num = sizeof(s_i2c_obj) / sizeof(s_i2c_obj[0]);

    for (i = 0; i < obj_num; i++)
    {
        struct rt_i2c_bit_ops *ops = &s_i2c_obj[i].ops;

        ops->data     = (void *)&s_i2c_config[i];
        ops->set_sda  = gd32_i2c_set_sda;
        ops->set_scl  = gd32_i2c_set_scl;
        ops->get_sda  = gd32_i2c_get_sda;
        ops->get_scl  = gd32_i2c_get_scl;
        ops->udelay   = gd32_i2c_delay_us;
        ops->delay_us = 5;
        ops->timeout  = 100;

        s_i2c_obj[i].bus.priv = ops;
        gd32_i2c_gpio_init(&s_i2c_config[i]);
        gd32_i2c_bus_recover(&s_i2c_config[i]);

        rt_err_t result = rt_i2c_bit_add_bus(&s_i2c_obj[i].bus, s_i2c_config[i].bus_name);
        RT_ASSERT(result == RT_EOK);
    }

    return RT_EOK;
}

INIT_BOARD_EXPORT(rt_hw_i2c_init);

#endif /* RT_USING_I2C */
