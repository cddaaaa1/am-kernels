#include <stdint.h>
#include <klib.h>

#define SRAM_BASE  0x0f000000u
#define PSRAM_BASE 0x80000000u
#define PSRAM_SIZE 0x00400000u
#define SDRAM_BASE 0xa0000000u
#define ONE_KB     0x400u

int main(const char *args) {
  const uintptr_t base = SDRAM_BASE;
  const uintptr_t end  = base + ONE_KB;
  uintptr_t addr;

  // 8-bit
  addr = base;
  do {
    *(volatile uint8_t *)addr = (uint8_t)addr;
    addr += 1;
  } while (addr < end);

  addr = base;
  do {
    uint8_t val = *(volatile uint8_t *)addr;
    if (val != (uint8_t)addr) {
      printf("[%d-bit] FAIL addr=0x%08x read=0x%08x\n", 8,
             (unsigned)addr, (unsigned)val);
      return 1;
    }
    addr += 1;
  } while (addr < end);
  printf("[%d-bit] PASS\n", 8);

  // 16-bit
  addr = base;
  do {
    *(volatile uint16_t *)addr = (uint16_t)addr;
    addr += 2;
  } while (addr < end);

  addr = base;
  do {
    uint16_t val = *(volatile uint16_t *)addr;
    if (val != (uint16_t)addr) {
      printf("[%d-bit] FAIL addr=0x%08x read=0x%08x\n", 16,
             (unsigned)addr, (unsigned)val);
      return 2;
    }
    addr += 2;
  } while (addr < end);
  printf("[%d-bit] PASS\n", 16);

  // 32-bit
  addr = base;
  do {
    *(volatile uint32_t *)addr = (uint32_t)addr;
    addr += 4;
  } while (addr < end);

  addr = base;
  do {
    uint32_t val = *(volatile uint32_t *)addr;
    if (val != (uint32_t)addr) {
      printf("[%d-bit] FAIL addr=0x%08x read=0x%08x\n", 32,
             (unsigned)addr, (unsigned)val);
      return 3;
    }
    addr += 4;
  } while (addr < end);
  printf("[%d-bit] PASS\n", 32);

  // 64-bit
  addr = base;
  do {
    *(volatile uint64_t *)addr = (uint64_t)addr;
    addr += 8;
  } while (addr < end);

  addr = base;
  do {
    uint64_t val = *(volatile uint64_t *)addr;
    if (val != (uint64_t)addr) {
      printf("[%d-bit] FAIL addr=0x%08x read=0x%08x%08x\n", 64,
             (unsigned)addr, (unsigned)(val >> 32), (unsigned)val);
      return 4;
    }
    addr += 8;
  } while (addr < end);
  printf("[%d-bit] PASS\n", 64);

  return 0;
}
