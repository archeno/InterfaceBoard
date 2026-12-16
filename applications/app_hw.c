#include "app_hw.h"
#include <finsh.h>
#include <rtdevice.h>
#include <stdlib.h>
#include <string.h>
#include <bsp_io.h>
#include <bsp_ext_input.h>
#include "app_display.h"
#include "app_storage.h"

static rt_bool_t s_ext_input_ready = RT_FALSE;
static rt_bool_t s_display_ready = RT_FALSE;
static rt_bool_t s_storage_ready = RT_FALSE;

#define APP_UART_COUNT      3U
#define APP_RS485_BAUDRATE  9600U

rt_err_t app_hw_init(void)
{
    rt_err_t ret;
    rt_err_t first_err = RT_EOK;

    bsp_io_init();

    ret = bsp_ext_input_init();
    s_ext_input_ready = (ret == RT_EOK) ? RT_TRUE : RT_FALSE;
    if ((ret != RT_EOK) && (first_err == RT_EOK))
    {
        first_err = ret;
    }

    ret = app_display_init();
    s_display_ready = (ret == RT_EOK) ? RT_TRUE : RT_FALSE;
    if ((ret != RT_EOK) && (first_err == RT_EOK))
    {
        first_err = ret;
    }

    ret = app_storage_init();
    s_storage_ready = (ret == RT_EOK) ? RT_TRUE : RT_FALSE;
    if ((ret != RT_EOK) && (first_err == RT_EOK))
    {
        first_err = ret;
    }

    return first_err;
}

static int hw(int argc, char **argv)
{
    rt_uint8_t i;
    rt_uint32_t ext = 0U;

    (void)argc;
    (void)argv;

    rt_kprintf("[hw] DI:");
    for (i = 0U; i < (rt_uint8_t)BSP_DI_MAX; i++)
    {
        rt_kprintf(" %u", (unsigned int)bsp_di_read((bsp_di_t)i));
    }

    if ((s_ext_input_ready == RT_TRUE) && (bsp_ext_input_read(&ext) == RT_EOK))
    {
        rt_kprintf(", EXT32: 0x%08x", (unsigned int)ext);
    }
    else
    {
        rt_kprintf(", EXT32: N/A");
    }

    rt_kprintf(", display:%s, eeprom:%s\n",
               (s_display_ready == RT_TRUE) ? "ok" : "err",
               (s_storage_ready == RT_TRUE) ? "ok" : "err");
    return 0;
}
MSH_CMD_EXPORT(hw, show hardware IO expander display and storage status);

static int io_test(int argc, char **argv)
{
    int ch;
    int level;
    rt_uint8_t i;

    if (argc < 2)
    {
        rt_kprintf("usage: io in | io exp | io out <1-12> <0|1> | io read\n");
        return 0;
    }

    if (strcmp(argv[1], "in") == 0)
    {
        rt_kprintf("[io] DI:");
        for (i = 0U; i < (rt_uint8_t)BSP_DI_MAX; i++)
        {
            rt_kprintf(" IN%02u=%u", (unsigned int)(i + 1U),
                       (unsigned int)bsp_di_read((bsp_di_t)i));
        }
        rt_kprintf("\n");
        return 0;
    }

    if (strcmp(argv[1], "read") == 0)
    {
        rt_kprintf("[io] DO:");
        for (i = 0U; i < (rt_uint8_t)BSP_DO_MAX; i++)
        {
            rt_kprintf(" O%02u=%u", (unsigned int)(i + 1U),
                       (unsigned int)bsp_do_read((bsp_do_t)i));
        }
        rt_kprintf("\n");
        return 0;
    }

    if (strcmp(argv[1], "exp") == 0)
    {
        rt_uint16_t chip0 = 0U;
        rt_uint16_t chip1 = 0U;
        rt_uint32_t ext = 0U;

        if (s_ext_input_ready != RT_TRUE)
        {
            rt_kprintf("[io] TCA9535 not ready\n");
            return 0;
        }
        if (bsp_ext_input_read(&ext) == RT_EOK)
        {
            (void)bsp_ext_input_read_chip(0U, &chip0);
            (void)bsp_ext_input_read_chip(1U, &chip1);
            rt_kprintf("[io] EXT32=0x%08x chip0=0x%04x chip1=0x%04x\n",
                       (unsigned int)ext, (unsigned int)chip0, (unsigned int)chip1);
        }
        else
        {
            rt_kprintf("[io] TCA9535 read failed\n");
        }
        return 0;
    }

    if (strcmp(argv[1], "out") == 0)
    {
        if (argc < 4)
        {
            rt_kprintf("usage: io out <1-12> <0|1>\n");
            return 0;
        }
        ch = atoi(argv[2]);
        level = atoi(argv[3]);
        if ((ch < 1) || (ch > (int)BSP_DO_MAX))
        {
            rt_kprintf("[io] invalid channel, must be 1..12\n");
            return 0;
        }
        bsp_do_write((bsp_do_t)(ch - 1), (level != 0) ? 1U : 0U);
        rt_kprintf("[io] O%02d = %d\n", ch, (int)bsp_do_read((bsp_do_t)(ch - 1)));
        return 0;
    }

    rt_kprintf("usage: io in | io exp | io out <1-12> <0|1> | io read\n");
    return 0;
}
MSH_CMD_EXPORT_ALIAS(io_test, io, io in exp out read);

static int seg_test(int argc, char **argv)
{
    rt_err_t ret;

    if (argc < 2)
    {
        rt_kprintf("usage: seg <text> | seg all | seg off | seg bright <0-7>\n");
        return 0;
    }

    if (s_display_ready != RT_TRUE)
    {
        rt_kprintf("[seg] display not initialized\n");
        return 0;
    }

    if (strcmp(argv[1], "all") == 0)
    {
        ret = app_display_all_on(RT_TRUE);
    }
    else if (strcmp(argv[1], "off") == 0)
    {
        ret = app_display_clear();
    }
    else if (strcmp(argv[1], "bright") == 0)
    {
        if (argc < 3)
        {
            rt_kprintf("usage: seg bright <0-7>\n");
            return 0;
        }
        ret = app_display_set_brightness((rt_uint8_t)atoi(argv[2]));
    }
    else
    {
        char text[13];
        rt_size_t len = strlen(argv[1]);
        if (len > 12U)
        {
            len = 12U;
        }
        memcpy(text, argv[1], len);
        text[len] = '\0';
        ret = app_display_show(text);
    }

    rt_kprintf("[seg] %s\n", (ret == RT_EOK) ? "ok" : "failed");
    return 0;
}
MSH_CMD_EXPORT_ALIAS(seg_test, seg, seg display test);

static rt_device_t rs485_open(rt_uint32_t port)
{
    char name[8];
    rt_device_t dev;
    struct serial_configure cfg = RT_SERIAL_CONFIG_DEFAULT;

    if ((port < 1U) || (port > APP_UART_COUNT))
    {
        return RT_NULL;
    }

    rt_snprintf(name, sizeof(name), "uart%u", (unsigned int)port);
    dev = rt_device_find(name);
    if (dev == RT_NULL)
    {
        rt_kprintf("[rs485] device %s not found\n", name);
        return RT_NULL;
    }

    if (rt_device_open(dev, RT_DEVICE_FLAG_RDWR | RT_DEVICE_FLAG_INT_RX) != RT_EOK)
    {
        rt_kprintf("[rs485] open %s failed\n", name);
        return RT_NULL;
    }

    cfg.baud_rate = APP_RS485_BAUDRATE;
    cfg.data_bits = DATA_BITS_8;
    cfg.stop_bits = STOP_BITS_1;
    cfg.parity = PARITY_NONE;
    (void)rt_device_control(dev, RT_DEVICE_CTRL_CONFIG, &cfg);
    return dev;
}

static int rs485_test(int argc, char **argv)
{
    rt_device_t dev;
    rt_uint32_t port;
    rt_size_t len = 0U;
    char buf[128];

    if ((argc < 3) || ((strcmp(argv[1], "send") != 0) && (strcmp(argv[1], "recv") != 0)))
    {
        rt_kprintf("usage: rs485 send <1-3> <text...> | rs485 recv <1-3> [timeout_ms]\n");
        return 0;
    }

    port = (rt_uint32_t)atoi(argv[2]);
    dev = rs485_open(port);
    if (dev == RT_NULL)
    {
        return 0;
    }

    if (strcmp(argv[1], "send") == 0)
    {
        int i;
        for (i = 3; i < argc; i++)
        {
            rt_size_t n = strlen(argv[i]);
            if ((len + n + 2U) >= sizeof(buf))
            {
                break;
            }
            if (i > 3)
            {
                buf[len++] = ' ';
            }
            memcpy(&buf[len], argv[i], n);
            len += n;
        }
        buf[len++] = '\r';
        buf[len++] = '\n';
        if (rt_device_write(dev, 0, buf, len) != len)
        {
            rt_kprintf("[rs485] send failed\n");
        }
        else
        {
            rt_kprintf("[rs485] uart%u sent %u bytes\n", (unsigned int)port, (unsigned int)len);
        }
        rt_thread_mdelay(2);
    }
    else
    {
        rt_uint32_t timeout_ms = (argc >= 4) ? (rt_uint32_t)atoi(argv[3]) : 1000U;
        rt_tick_t timeout = rt_tick_from_millisecond((rt_int32_t)timeout_ms);
        rt_tick_t start = rt_tick_get();
        rt_uint8_t data[128];
        rt_size_t total = 0U;
        rt_size_t i;

        if (timeout == 0U)
        {
            timeout = 1U;
        }

        while ((rt_tick_get() - start) < timeout)
        {
            rt_size_t n = rt_device_read(dev, 0, &data[total], sizeof(data) - total);
            if (n > 0U)
            {
                total += n;
                if (total >= sizeof(data))
                {
                    break;
                }
            }
            rt_thread_mdelay(1);
        }

        rt_kprintf("[rs485] uart%u recv %u bytes:", (unsigned int)port, (unsigned int)total);
        for (i = 0U; i < total; i++)
        {
            rt_kprintf(" %02X", (unsigned int)data[i]);
        }
        rt_kprintf("\n");
    }

    rt_device_close(dev);
    return 0;
}
MSH_CMD_EXPORT_ALIAS(rs485_test, rs485, rs485 send or recv test);

static int eeprom_test(int argc, char **argv)
{
    rt_err_t ret;

    if (argc < 2)
    {
        rt_kprintf("usage: eeprom test [addr] | eeprom read <addr> <len> | eeprom write <addr> <text...>\n");
        return 0;
    }

    if (s_storage_ready != RT_TRUE)
    {
        rt_kprintf("[eeprom] not initialized\n");
        return 0;
    }

    if (strcmp(argv[1], "test") == 0)
    {
        static const rt_uint8_t pattern[16] = {
            0x55U, 0xAAU, 0x00U, 0xFFU, 0x12U, 0x34U, 0x56U, 0x78U,
            0x9AU, 0xBCU, 0xDEU, 0xF0U, 0x01U, 0x02U, 0x03U, 0x04U
        };
        rt_uint8_t readback[16];
        rt_uint16_t addr = (argc >= 3) ? (rt_uint16_t)strtol(argv[2], RT_NULL, 0) : 0x00F0U;

        ret = app_storage_write(addr, pattern, sizeof(pattern));
        if (ret == RT_EOK)
        {
            ret = app_storage_read(addr, readback, sizeof(readback));
        }
        if ((ret == RT_EOK) && (memcmp(pattern, readback, sizeof(pattern)) == 0))
        {
            rt_kprintf("[eeprom] pass at 0x%02x (16 bytes, 2 pages)\n", (unsigned int)addr);
        }
        else
        {
            rt_kprintf("[eeprom] fail at 0x%02x (ret=%d)\n", (unsigned int)addr, (int)ret);
        }
        return 0;
    }

    if (strcmp(argv[1], "read") == 0)
    {
        rt_uint16_t addr;
        rt_size_t len;
        rt_uint8_t buf[64];
        rt_size_t i;

        if (argc < 4)
        {
            rt_kprintf("usage: eeprom read <addr> <len>\n");
            return 0;
        }
        addr = (rt_uint16_t)strtol(argv[2], RT_NULL, 0);
        len = (rt_size_t)atoi(argv[3]);
        if (len > sizeof(buf))
        {
            len = sizeof(buf);
        }
        if (app_storage_read(addr, buf, len) != RT_EOK)
        {
            rt_kprintf("[eeprom] read failed\n");
            return 0;
        }
        rt_kprintf("[eeprom] %02x:", (unsigned int)addr);
        for (i = 0U; i < len; i++)
        {
            rt_kprintf(" %02X", (unsigned int)buf[i]);
        }
        rt_kprintf("\n");
        return 0;
    }

    if (strcmp(argv[1], "write") == 0)
    {
        rt_uint16_t addr;
        char buf[64];
        rt_size_t len = 0U;
        int i;

        if (argc < 4)
        {
            rt_kprintf("usage: eeprom write <addr> <text...>\n");
            return 0;
        }
        addr = (rt_uint16_t)strtol(argv[2], RT_NULL, 0);
        for (i = 3; i < argc; i++)
        {
            rt_size_t n = strlen(argv[i]);
            if ((len + n + 1U) >= sizeof(buf))
            {
                break;
            }
            if (i > 3)
            {
                buf[len++] = ' ';
            }
            memcpy(&buf[len], argv[i], n);
            len += n;
        }
        ret = app_storage_write(addr, buf, len);
        rt_kprintf("[eeprom] write %u bytes at 0x%02x: %s\n",
                   (unsigned int)len, (unsigned int)addr,
                   (ret == RT_EOK) ? "ok" : "failed");
        return 0;
    }

    rt_kprintf("usage: eeprom test [addr] | eeprom read <addr> <len> | eeprom write <addr> <text...>\n");
    return 0;
}
MSH_CMD_EXPORT_ALIAS(eeprom_test, eeprom, eeprom test read write);
