#include "drv_usart.h"

#ifdef RT_USING_SERIAL

#if !defined(BSP_USING_UART0) && !defined(BSP_USING_UART1) && !defined(BSP_USING_UART2) && !defined(BSP_USING_UART3)
#error "Please define at least one BSP_USING_UARTx in rtconfig.h"
#endif

#if defined(BSP_USING_UART0)
static struct rt_serial_device serial0;

void USART0_IRQHandler(void)
{
    rt_interrupt_enter();
    rt_hw_serial_isr(&serial0, RT_SERIAL_EVENT_RX_IND);
    rt_interrupt_leave();
}
#endif

#if defined(BSP_USING_UART1)
static struct rt_serial_device serial1;

void USART1_IRQHandler(void)
{
    rt_interrupt_enter();
    rt_hw_serial_isr(&serial1, RT_SERIAL_EVENT_RX_IND);
    rt_interrupt_leave();
}
#endif

#if defined(BSP_USING_UART2)
static struct rt_serial_device serial2;

void USART2_IRQHandler(void)
{
    rt_interrupt_enter();
    rt_hw_serial_isr(&serial2, RT_SERIAL_EVENT_RX_IND);
    rt_interrupt_leave();
}
#endif

#if defined(BSP_USING_UART3)
static struct rt_serial_device serial3;

void UART3_IRQHandler(void)
{
    rt_interrupt_enter();
    rt_hw_serial_isr(&serial3, RT_SERIAL_EVENT_RX_IND);
    rt_interrupt_leave();
}
#endif

static const struct gd32_uart uart_obj[] = {
#ifdef BSP_USING_UART0
    {
        .uart_periph = USART0,
        .irqn = USART0_IRQn,
        .periph_clk = RCU_USART0,
        .gpio_clk = RCU_GPIOA,
        .gpio_port = GPIOA,
        .af = GPIO_AF_7,
        .tx_pin = GPIO_PIN_9,
        .rx_pin = GPIO_PIN_10,
        .serial = &serial0,
        .device_name = "uart0",
        .default_baud = 115200U,
    },
#endif
#ifdef BSP_USING_UART1
    {
        .uart_periph = USART1,
        .irqn = USART1_IRQn,
        .periph_clk = RCU_USART1,
        .gpio_clk = RCU_GPIOA,
        .gpio_port = BSP_UART1_GPIO_PORT,
        .af = BSP_UART1_AF,
        .tx_pin = BSP_UART1_TX_PIN,
        .rx_pin = BSP_UART1_RX_PIN,
        .serial = &serial1,
        .device_name = "uart1",
        .default_baud = BSP_UART1_BAUD_RATE,
    },
#endif
#ifdef BSP_USING_UART2
    {
        .uart_periph = USART2,
        .irqn = USART2_IRQn,
        .periph_clk = RCU_USART2,
        .gpio_clk = RCU_GPIOC,
        .gpio_port = BSP_UART2_GPIO_PORT,
        .af = BSP_UART2_AF,
        .tx_pin = BSP_UART2_TX_PIN,
        .rx_pin = BSP_UART2_RX_PIN,
        .serial = &serial2,
        .device_name = "uart2",
        .default_baud = BSP_UART2_BAUD_RATE,
    },
#endif
#ifdef BSP_USING_UART3
    {
        .uart_periph = UART3,
        .irqn = UART3_IRQn,
        .periph_clk = RCU_UART3,
        .gpio_clk = RCU_GPIOA,
        .gpio_port = BSP_UART3_GPIO_PORT,
        .af = BSP_UART3_AF,
        .tx_pin = BSP_UART3_TX_PIN,
        .rx_pin = BSP_UART3_RX_PIN,
        .serial = &serial3,
        .device_name = "uart3",
        .default_baud = BSP_UART3_BAUD_RATE,
    },
#endif
};

static void gd32_uart_gpio_init(const struct gd32_uart *uart)
{
    rcu_periph_clock_enable(uart->gpio_clk);
    rcu_periph_clock_enable(uart->periph_clk);

    gpio_af_set(uart->gpio_port, uart->af, uart->tx_pin | uart->rx_pin);
    gpio_mode_set(uart->gpio_port, GPIO_MODE_AF, GPIO_PUPD_PULLUP, uart->tx_pin | uart->rx_pin);
    gpio_output_options_set(uart->gpio_port, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, uart->tx_pin | uart->rx_pin);

    NVIC_SetPriority(uart->irqn, 0);
    NVIC_EnableIRQ(uart->irqn);
}

static rt_err_t gd32_uart_configure(struct rt_serial_device *serial, struct serial_configure *cfg)
{
    const struct gd32_uart *uart = (const struct gd32_uart *)serial->parent.user_data;

    RT_ASSERT(uart != RT_NULL);
    RT_ASSERT(cfg != RT_NULL);

    gd32_uart_gpio_init(uart);

    usart_deinit(uart->uart_periph);
    usart_baudrate_set(uart->uart_periph, cfg->baud_rate);

    switch (cfg->data_bits)
    {
    case DATA_BITS_9:
        usart_word_length_set(uart->uart_periph, USART_WL_9BIT);
        break;
    default:
        usart_word_length_set(uart->uart_periph, USART_WL_8BIT);
        break;
    }

    switch (cfg->stop_bits)
    {
    case STOP_BITS_2:
        usart_stop_bit_set(uart->uart_periph, USART_STB_2BIT);
        break;
    default:
        usart_stop_bit_set(uart->uart_periph, USART_STB_1BIT);
        break;
    }

    switch (cfg->parity)
    {
    case PARITY_ODD:
        usart_parity_config(uart->uart_periph, USART_PM_ODD);
        break;
    case PARITY_EVEN:
        usart_parity_config(uart->uart_periph, USART_PM_EVEN);
        break;
    default:
        usart_parity_config(uart->uart_periph, USART_PM_NONE);
        break;
    }

    usart_receive_config(uart->uart_periph, USART_RECEIVE_ENABLE);
    usart_transmit_config(uart->uart_periph, USART_TRANSMIT_ENABLE);
    usart_enable(uart->uart_periph);

    return RT_EOK;
}

static rt_err_t gd32_uart_control(struct rt_serial_device *serial, int cmd, void *arg)
{
    const struct gd32_uart *uart = (const struct gd32_uart *)serial->parent.user_data;

    (void)arg;

    RT_ASSERT(uart != RT_NULL);

    switch (cmd)
    {
    case RT_DEVICE_CTRL_CLR_INT:
        NVIC_DisableIRQ(uart->irqn);
        usart_interrupt_disable(uart->uart_periph, USART_INT_RBNE);
        break;
    case RT_DEVICE_CTRL_SET_INT:
        usart_interrupt_enable(uart->uart_periph, USART_INT_RBNE);
        NVIC_EnableIRQ(uart->irqn);
        break;
    default:
        break;
    }

    return RT_EOK;
}

static int gd32_uart_putc(struct rt_serial_device *serial, char ch)
{
    const struct gd32_uart *uart = (const struct gd32_uart *)serial->parent.user_data;

    while (RESET == usart_flag_get(uart->uart_periph, USART_FLAG_TBE))
    {
    }
    usart_data_transmit(uart->uart_periph, (uint32_t)ch);

    return RT_EOK;
}

static int gd32_uart_getc(struct rt_serial_device *serial)
{
    const struct gd32_uart *uart = (const struct gd32_uart *)serial->parent.user_data;

    if (usart_flag_get(uart->uart_periph, USART_FLAG_RBNE) != RESET)
    {
        return (int)usart_data_receive(uart->uart_periph);
    }

    return -1;
}

static const struct rt_uart_ops gd32_uart_ops = {
    .configure = gd32_uart_configure,
    .control = gd32_uart_control,
    .putc = gd32_uart_putc,
    .getc = gd32_uart_getc,
    .dma_transmit = RT_NULL,
};

int rt_hw_usart_init(void)
{
    struct serial_configure config = RT_SERIAL_CONFIG_DEFAULT;
    rt_size_t i;

    for (i = 0; i < sizeof(uart_obj) / sizeof(uart_obj[0]); i++)
    {
        uart_obj[i].serial->ops = &gd32_uart_ops;
        uart_obj[i].serial->config = config;
        if (uart_obj[i].default_baud != 0U)
        {
            uart_obj[i].serial->config.baud_rate = uart_obj[i].default_baud;
        }

        rt_err_t result = rt_hw_serial_register(uart_obj[i].serial, uart_obj[i].device_name,
                                                RT_DEVICE_FLAG_RDWR | RT_DEVICE_FLAG_INT_RX, (void *)&uart_obj[i]);
        RT_ASSERT(result == RT_EOK);
    }

    return RT_EOK;
}

INIT_BOARD_EXPORT(rt_hw_usart_init);

#endif /* RT_USING_SERIAL */
