// Workbench 6b614bccc980: boot from MROM with BitRev on SPI SS7.
// XIP instruction fetches would reselect Flash on SS0 during this test.
#include <stdint.h>

#define SPI_BASE    0x10001000u
#define SPI_TX0     (SPI_BASE + 0x00u)
#define SPI_RX      (SPI_BASE + 0x00u)
#define SPI_CTRL    (SPI_BASE + 0x10u)
#define SPI_DIVIDER (SPI_BASE + 0x14u)
#define SPI_SS      (SPI_BASE + 0x18u)

int main(const char *args) {
  const uint32_t input = 0x01u;
  // [13:11] ASS=1, IE=0, LSB=0: automatic select, polling, MSB first.
  // [10:9] TX_NEG=0, RX_NEG=1: transmit on rising, sample on falling.
  // [8:0] GO=0, reserved=0, CHAR_LEN=16: 8 input bits + 8 response bits.
  const uint32_t ctrl = 0x2210u;
  const uint32_t go = 1u << 8;

  *(volatile uint32_t *)SPI_TX0     = input << 8;
  *(volatile uint32_t *)SPI_CTRL    = ctrl;
  *(volatile uint32_t *)SPI_DIVIDER = 1u;
  *(volatile uint32_t *)SPI_SS      = 1u << 7;
  *(volatile uint32_t *)SPI_CTRL    = ctrl | go;

  while ((*(volatile uint32_t *)SPI_CTRL & go) != 0) {}
  uint32_t received = *(volatile uint32_t *)SPI_RX & 0xffu;
  return received == 0x80u ? 0 : 1;
}
