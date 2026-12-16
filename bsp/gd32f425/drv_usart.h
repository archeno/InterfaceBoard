#ifndef DRV_USART_H__
#define DRV_USART_H__

#include <rthw.h>
#include <rtthread.h>
#include <board.h>

#ifdef __cplusplus
extern "C" {
#endif

struct gd32_uart
{
    uint32_t uart_periph;
    IRQn_Type irqn;
    rcu_periph_enum periph_clk;
    rcu_periph_enum gpio_clk;
    uint32_t gpio_port;
    uint32_t af;
    uint32_t tx_pin;
    uint32_t rx_pin;
    struct rt_serial_device *serial;
    const char *device_name;
    uint32_t default_baud;
};

int rt_hw_usart_init(void);

#ifdef __cplusplus
}
#endif

#endif /* DRV_USART_H__ */
