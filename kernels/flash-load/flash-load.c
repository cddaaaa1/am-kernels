// Workbench dc4aa130136b: boot from MROM and load char_test.bin (24 bytes) into Flash.
// Keep instruction fetches off SPI while copying the payload to SRAM.
#include <stdint.h>

#define SPI_BASE    0x10001000u
#define SPI_TX0     (SPI_BASE + 0x00u)
#define SPI_TX1     (SPI_BASE + 0x04u)
#define SPI_RX      (SPI_BASE + 0x00u)
#define SPI_CTRL    (SPI_BASE + 0x10u)
#define SPI_DIVIDER (SPI_BASE + 0x14u)
#define SPI_SS      (SPI_BASE + 0x18u)

uint32_t flash_read(uint32_t addr) {
  const uint32_t cmd = 0x03;
  uint32_t TX1_input = (cmd << 24) | (addr & 0x00ffffffu);
  uint32_t TX0_input = 0u; 
  // [13:11] ASS=1, IE=0, LSB=0
  // [10:9] TX_NEG=1, RX_NEG=0
  // [8:0] GO=0, reserved=0, CHAR_LEN=64
  const uint32_t ctrl = 0x2440u;
  const uint32_t go = 1u << 8;

  *(volatile uint32_t *)SPI_TX0     = TX0_input;
  *(volatile uint32_t *)SPI_TX1     = TX1_input;
  *(volatile uint32_t *)SPI_CTRL    = ctrl;
  *(volatile uint32_t *)SPI_DIVIDER = 1u;
  *(volatile uint32_t *)SPI_SS      = 1u << 0;
  *(volatile uint32_t *)SPI_CTRL    = ctrl | go;

  while ((*(volatile uint32_t *)SPI_CTRL & go) != 0) {}
  uint32_t received = *(volatile uint32_t *)SPI_RX;
  return ((received & 0xff000000u) >> 24) |
       ((received & 0x00ff0000u) >>  8) |
       ((received & 0x0000ff00u) <<  8) |
       ((received & 0x000000ffu) << 24);
} 

#define SRAM_BASE 0x0f000000u

int main(const char *args) {
  uint32_t offset = 0;
  while(offset < 24){
    *(volatile uint32_t *)(SRAM_BASE + offset) = flash_read(offset); 
    offset += 4; 
  }
  asm volatile("jr %0" :: "r"(SRAM_BASE));
  return 1; // should not reach here 
}
