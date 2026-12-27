#include <stdint.h>
#include <klib.h>

#define SRAM_BASE  0x0f000000u
#define PSRAM_BASE 0x80000000u

int main(const char *args) {
  const uintptr_t base = PSRAM_BASE;
  const uintptr_t end = base + 0x10u;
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
    printf("[ 8-bit] addr=0x%08x read=0x%02x %s\n",
           (unsigned)addr, (unsigned)val, val == (uint8_t)addr ? "PASS" : "FAIL");
    if (val != (uint8_t)addr) return 1;
    addr += 1;
  } while (addr < end);

  // 16-bit
  addr = base;
  do {
    *(volatile uint16_t *)addr = (uint16_t)addr;
    addr += 2;
  } while (addr < end);

  addr = base;
  do {
    uint16_t val = *(volatile uint16_t *)addr;
    printf("[16-bit] addr=0x%08x read=0x%04x %s\n",
           (unsigned)addr, (unsigned)val, val == (uint16_t)addr ? "PASS" : "FAIL");
    if (val != (uint16_t)addr) return 2;
    addr += 2;
  } while (addr < end);

  // 32-bit
  addr = base;
  do {
    *(volatile uint32_t *)addr = (uint32_t)addr;
    addr += 4;
  } while (addr < end);

  addr = base;
  do {
    uint32_t val = *(volatile uint32_t *)addr;
    printf("[32-bit] addr=0x%08x read=0x%08x %s\n",
           (unsigned)addr, (unsigned)val, val == (uint32_t)addr ? "PASS" : "FAIL");
    if (val != (uint32_t)addr) return 3;
    addr += 4;
  } while (addr < end);

  // 64-bit
  addr = base;
  do {
    *(volatile uint64_t *)addr = (uint64_t)addr;
    addr += 8;
  } while (addr < end);

  addr = base;
  do {
    uint64_t val = *(volatile uint64_t *)addr;
    printf("[64-bit] addr=0x%08x read=0x%08x%08x %s\n",
           (unsigned)addr, (unsigned)(val >> 32), (unsigned)val, val == (uint64_t)addr ? "PASS" : "FAIL");
    if (val != (uint64_t)addr) return 4;
    addr += 8;
  } while (addr < end);

  return 0;
}
