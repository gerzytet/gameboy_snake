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

struct Segment segments[32];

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
  set_interrupts(IEF_VBLANK);
  enable_interrupts();

  while (1) {
    HALT;
    HALT;
    HALT;
    HALT;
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
    segments[length].x = segments[length-1].x+vx;
    segments[length].y = segments[length-1].y+vy;
    HALT;

    if (joypad() & J_START) {
      set_bkg_tile_xy(segments[length-1].x, segments[length-1].y, 2);
      set_bkg_tile_xy(segments[length].x, segments[length].y, 1);
      length++;
    } else {
      set_bkg_tile_xy(segments[0].x, segments[0].y, 0);
      set_bkg_tile_xy(segments[length-1].x, segments[length-1].y, 2);
      set_bkg_tile_xy(segments[length].x, segments[length].y, 1);
      memmove(segments, segments+1, sizeof(struct Segment)*length);

    }
  }
}
