#include "board_config.h"
#include "drv_gpio.h"
#include <bsp_led.h>
#include <rtdevice.h>

#define LED0_PIN GET_PIN(BSP_LED0_PORT, BSP_LED0_PIN)

rt_err_t bsp_led_init(void) {
  rt_pin_mode(LED0_PIN, PIN_MODE_OUTPUT);
  bsp_led_off();
  return RT_EOK;
}

void bsp_led_on(void) {
  rt_pin_write(LED0_PIN, BSP_LED0_ACTIVE_LEVEL ? PIN_HIGH : PIN_LOW);
}

void bsp_led_off(void) {
  rt_pin_write(LED0_PIN, BSP_LED0_ACTIVE_LEVEL ? PIN_LOW : PIN_HIGH);
}

void bsp_led_toggle(void) {
  rt_pin_write(LED0_PIN, bsp_led_get() == PIN_HIGH ? PIN_LOW : PIN_HIGH);
}

rt_base_t bsp_led_get(void) { return rt_pin_read(LED0_PIN); }
