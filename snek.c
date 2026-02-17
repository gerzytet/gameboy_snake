#include <gb/gb.h>
#include <gb/cgb.h>
#include <stdint.h>
#include <string.h>

#include "snek_bg.c"
#include "pals.c"

struct Segment {
  uint8_t x;
  uint8_t y;
};

struct VRAM_queue_item {
  uint8_t* addr;
  uint8_t value;
};

struct Segment segments[255];
struct VRAM_queue_item VRAM_queue[32];
uint8_t queue_len = 0;

void queue(uint8_t* addr, uint8_t value) {
  VRAM_queue[queue_len].addr = addr;
  VRAM_queue[queue_len].value = value;
  queue_len++;
}

/*void do_queue(void) {
  static struct VRAM_queue_item *ptr;
  ptr = VRAM_queue;
  while (queue_len) {
    *(ptr->addr) = ptr->value;
    ptr++;
    queue_len--;
  }
}*/

void do_queue(void);

#define HALT __asm__("halt");

void main(void)
{

  disable_interrupts();
  DISPLAY_OFF;
  LCDC_REG = LCDCF_OFF | LCDCF_WIN9800 | LCDCF_WINOFF | LCDCF_BG8800 | LCDCF_BG9800 | LCDCF_OBJ8 | LCDCF_OBJOFF | LCDCF_BGON;

  init_bkg(0);
  set_bkg_data(0, 3, BG_tiles);
  set_bkg_palette(0, 1, bg_palette);

  segments[0].x = 0;
  segments[0].y = 0;
  segments[0].x = 1;
  segments[0].y = 0;
  static uint8_t length = 2;
  static uint8_t vx = 1;
  static uint8_t vy = 0;

  DISPLAY_ON;
  add_VBL(do_queue);
  set_interrupts(IEF_VBLANK);
  enable_interrupts();

  while (1) {
    static uint8_t joy;
    joy = joypad();
    vx = vy = 0;
    if (joy & J_UP) {
      vy = 255;
    } else if (joy & J_DOWN) {
      vy = 1;
    } else if (joy & J_LEFT) {
      vx = 255;
    } else if (joy & J_RIGHT) {
      vx = 1;
    }

    uint8_t next_x = segments[length-1].x+vx;
    uint8_t next_y = segments[length-1].y+vy;
    if (next_x == 20) {
      next_x = 0;
    }
    if (next_x == 255) {
      next_x = 19;
    }
    if (next_y == 18) {
      next_y = 0;
    }
    if (next_y == 255) {
      next_y = 17;
    }
    segments[length].x = next_x;
    segments[length].y = next_y;

    if (joypad() & J_START) {
      queue(get_bkg_xy_addr(segments[length-1].x, segments[length-1].y), 2);
      queue(get_bkg_xy_addr(segments[length].x, segments[length].y), 1);
      length++;
    } else {
      queue(get_bkg_xy_addr(segments[0].x, segments[0].y), 0);
      queue(get_bkg_xy_addr(segments[length-1].x, segments[length-1].y), 2);
      queue(get_bkg_xy_addr(segments[length].x, segments[length].y), 1);
      memmove(segments, segments+1, sizeof(struct Segment)*length);
    }
    HALT;
    HALT;
    HALT;
    HALT;
    HALT;
  }
}
