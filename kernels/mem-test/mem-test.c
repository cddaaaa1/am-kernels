#include <stdint.h>

#define SRAM_BASE 0x0f000000u

#include <stdint.h>

#define SRAM_BASE 0x0f000000u

int main(const char *args) {
  uintptr_t addr;

  // 8-bit
  addr = SRAM_BASE;
  do {
    *(volatile uint8_t *)addr = (uint8_t)addr;
    addr += 1;
  } while (addr < SRAM_BASE + 0x10u);

  addr = SRAM_BASE;
  do {
    if (*(volatile uint8_t *)addr != (uint8_t)addr) return 1;
    addr += 1;
  } while (addr < SRAM_BASE + 0x10u);

  // 16-bit
  addr = SRAM_BASE;
  do {
    *(volatile uint16_t *)addr = (uint16_t)addr;
    addr += 2;
  } while (addr < SRAM_BASE + 0x10u);

  addr = SRAM_BASE;
  do {
    if (*(volatile uint16_t *)addr != (uint16_t)addr) return 2;
    addr += 2;
  } while (addr < SRAM_BASE + 0x10u);

  // 32-bit
  addr = SRAM_BASE;
  do {
    *(volatile uint32_t *)addr = (uint32_t)addr;
    addr += 4;
  } while (addr < SRAM_BASE + 0x10u);

  addr = SRAM_BASE;
  do {
    if (*(volatile uint32_t *)addr != (uint32_t)addr) return 3;
    addr += 4;
  } while (addr < SRAM_BASE + 0x10u);

  // 64-bit
  addr = SRAM_BASE;
  do {
    *(volatile uint64_t *)addr = (uint64_t)addr;
    addr += 8;
  } while (addr < SRAM_BASE + 0x10u);

  addr = SRAM_BASE;
  do {
    if (*(volatile uint64_t *)addr != (uint64_t)addr) return 4;
    addr += 8;
  } while (addr < SRAM_BASE + 0x10u);

  return 0;
}
