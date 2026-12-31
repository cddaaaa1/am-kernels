#include <am.h>
#include <klib-macros.h>
#include <klib.h>

#define GPIO_BASE 0x10002000u
#define GPIO_LED  (GPIO_BASE + 0x0)
#define GPIO_SW   (GPIO_BASE + 0x4)

#define PASSWORD 0x1234u

int main(const char *args) {
  volatile uint32_t *led = (volatile uint32_t *)GPIO_LED;
  volatile uint32_t *sw  = (volatile uint32_t *)GPIO_SW;

  *led = 0;
  uint32_t last_sw = *sw & 0xffffu;

  while (1) {
    uint32_t curr_sw = *sw & 0xffffu;
    if (curr_sw == last_sw) continue; // ignore unchanged switch value
    last_sw = curr_sw;

    if (curr_sw == PASSWORD) break;
    printf("WRONG PASSWORD! sw = 0x%04x\n", curr_sw); 
  }

  *led = 0xffff; // light all LEDs
  while (1) ;
  return 0;
}
