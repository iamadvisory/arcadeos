#ifndef ARCADEOS_FB_H
#define ARCADEOS_FB_H

#include <stdint.h>
#include "boot_info.h"

void draw_background(const BootInfo *boot_info, uint32_t colour);
void draw_rgba_pic_at(const BootInfo *boot_info, const uint8_t *pic, uint32_t pic_width, uint32_t pic_height, uint32_t dst_x, uint32_t dst_y);
void write(const BootInfo *boot_info, const uint8_t font[128][8], const char *text);
void write_at(const BootInfo *boot_info, const uint8_t font[128][8], const char *text, uint32_t x, uint32_t y);

#endif // ARCADEOS_FB_H
