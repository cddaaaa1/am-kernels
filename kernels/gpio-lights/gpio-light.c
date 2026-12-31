#include <am.h>
#include <klib-macros.h>

#define GPIO_BASE 0x10002000u
#define GPIO_LED  (GPIO_BASE + 0x0)
#define GPIO_SW   (GPIO_BASE + 0x4)

static void delay(void) {
  for (volatile int i = 0; i < 1000; i++) ;
}

int main(const char *args) {
  volatile uint32_t *led = (volatile uint32_t *)GPIO_LED;
  uint32_t led_mask = 1;

  while (1) {
    *led = led_mask;
    delay();
    led_mask <<= 1;
    if (led_mask == 0x10000) led_mask = 1;
  }
  return 0;
}
