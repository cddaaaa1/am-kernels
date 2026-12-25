// Combine MROM boot and char_test.bin in Flash (workbench dc4aa130136b)
// with XIP reads (ysyxSoC d263630a2747). Flash boot copies this test's own _start.
#include <stdint.h>


#define SRAM_BASE 0x0f000000u
#define FLASH_BASE 0x30000000u

int main(const char *args) {
  uint32_t offset = 0;
  while(offset < 24){
    // *(volatile uint32_t *)(SRAM_BASE + offset) = flash_read(offset);
    *(volatile uint32_t *)(SRAM_BASE + offset) = *(volatile uint32_t *)(FLASH_BASE + offset);
    offset += 4;
  }
  asm volatile("jr %0" :: "r"(SRAM_BASE));
  return 1; // should not reach here
}
