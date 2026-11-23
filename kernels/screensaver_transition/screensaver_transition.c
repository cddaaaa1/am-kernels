#include <am.h>
#include <klib.h>
#include <klib-macros.h>

#define WIDTH 400
#define HEIGHT 300
#define TRANSITION_STEPS 100
#define SLOW_STEP_US 20000
#define FAST_STEP_US 1000

// #define NAMEINIT(key)  [ AM_KEY_##key ] = #key,
// static const char *names[] = {
//   AM_KEYS(NAMEINIT)
// };

static int step_us = SLOW_STEP_US;

static const uint32_t colors[] = {
  0x000000, 0xff0000, 0x00ff00, 0x0000ff,
  0xffff00, 0xff00ff, 0x00ffff, 0xffffff
};

static bool has_uart, has_kbd;

void draw(uint32_t color) {
  static uint32_t color_buf[WIDTH * HEIGHT];
  for (int i = 0; i < WIDTH * HEIGHT; i++) {
    color_buf[i] = color;
  }
  io_write(AM_GPU_FBDRAW, 0, 0, color_buf, WIDTH, HEIGHT, true);
}

static uint32_t next_color(uint32_t current) {
  uint32_t target;
  do {
    target = colors[rand() % LENGTH(colors)];
  } while (target == current);
  return target;
}

static uint32_t interpolate(uint32_t start, uint32_t target, int step) {
  uint32_t color = 0;
  for (int shift = 0; shift <= 16; shift += 8) {
    int from = (start >> shift) & 0xff;
    int to = (target >> shift) & 0xff;
    int value = from + (to - from) * step / TRANSITION_STEPS;
    color = color | (uint32_t)value << shift;
  }
  return color;
}

static void handle_key() {
  if (has_uart) {
    while (1) {
      char ch = io_read(AM_UART_RX).data;
      if (ch == (char)-1) break;
      printf("Got (uart): %c (%d)\n", ch, ch & 0xff);
    }
  }

  if (has_kbd) {
    while (1) {
      AM_INPUT_KEYBRD_T ev = io_read(AM_INPUT_KEYBRD);
      if (ev.keycode == AM_KEY_NONE) break;
      // printf("Got  (kbd): %s (%d) %s\n", names[ev.keycode], ev.keycode, ev.keydown ? "DOWN" : "UP");
      if (ev.keycode == AM_KEY_ESCAPE && ev.keydown) {
        halt(0);
      }else if (ev.keydown){
        step_us = FAST_STEP_US; 
      }else{
        step_us = SLOW_STEP_US;
      }

    }
  }
}

int main() {
  ioe_init();
  srand((unsigned int)io_read(AM_TIMER_UPTIME).us);

  uint32_t current = 0x0000ff;
  draw(current);


  has_uart = io_read(AM_UART_CONFIG).present;
  has_kbd = io_read(AM_INPUT_CONFIG).present;

  while (1) {
    uint32_t target = next_color(current);
    uint64_t last_us = io_read(AM_TIMER_UPTIME).us;
    int step = 1;

    while (step <= TRANSITION_STEPS) {
      handle_key();

      uint64_t now_us = io_read(AM_TIMER_UPTIME).us;
      if (now_us - last_us >= (uint64_t)step_us) {
        draw(interpolate(current, target, step));
        last_us = io_read(AM_TIMER_UPTIME).us;
        step++;
      }
    }

    current = target;
  }
}
