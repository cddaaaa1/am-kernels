#include <am.h>
#include <klib-macros.h>
#include <klib.h>

#define GPIO_BASE 0x10002000u
#define GPIO_SEG  (GPIO_BASE + 0x8)

int main(const char *args) {
  volatile uint32_t *seg = (volatile uint32_t *)GPIO_SEG;
  uint32_t ysyx_id;
  asm volatile("csrr %0, marchid" : "=r"(ysyx_id));

  *seg = ysyx_id;
  printf("seg = 0x%08x, correct id = 0x%08x \n", *seg, 	0x018E4248); 
  while (1) ;
  return 0;
}
