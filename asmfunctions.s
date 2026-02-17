.globl _do_queue
.area _CODE
_do_queue:
  ld a, (_queue_len)
  or a
  ret z
  ld b, a
  ld hl, #_VRAM_queue
  .loop:
    ld e, (hl)
    inc hl
    ld d, (hl)
    inc hl
    ld a, (hl+)
    ld (de), a
    dec b
    jr nz, .loop
  xor a
  ld (_queue_len), a
  ret
