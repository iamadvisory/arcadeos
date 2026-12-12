#include <stdint.h>
#include "boot_info.h"

static uint32_t cursor_x = 0;
static uint32_t cursor_y = 0;
const uint32_t white = 0x00FFFFFF;

void draw_background(const BootInfo *boot_info, uint32_t colour) {
    if (boot_info && boot_info->framebuffer_base != 0) {
       volatile uint32_t *fb = (volatile uint32_t *)(uintptr_t)boot_info->framebuffer_base;
        for (uint32_t y = 0; y < boot_info->height; y++) {
            uint64_t background_row = (uint64_t)y * boot_info->pixels_per_scan_line;
            for (uint32_t x = 0; x < boot_info->width; x++) {
                fb[background_row + x] = colour;
            }
        }
    }
}

void draw_rgba_pic_at(const BootInfo *boot_info, const uint8_t *pic, uint32_t pic_width, uint32_t pic_height, uint32_t dst_x, uint32_t dst_y) {
    if (!boot_info || !boot_info->framebuffer_base || !pic) {
        return;
    }

    volatile uint32_t *fb = (volatile uint32_t *)(uintptr_t)boot_info->framebuffer_base;

    for (uint32_t y = 0; y < pic_height; y++) {
        uint32_t screen_y = dst_y + y;
        if (screen_y >= boot_info->height) {
            break;
        }

        uint64_t fb_row = (uint64_t)screen_y * boot_info->pixels_per_scan_line;
        uint64_t pic_row = (uint64_t)y * pic_width;

        for (uint32_t x = 0; x < pic_width; x++) {
            uint32_t screen_x = dst_x + x;
            if (screen_x >= boot_info->width) {
                break;
            }

            uint64_t idx = (pic_row + x) * 4u;
            uint8_t r = pic[idx];
            uint8_t g = pic[idx + 1];
            uint8_t b = pic[idx + 2];
            uint8_t a = pic[idx + 3];

            if (a == 0) {
                continue;
            }

            fb[fb_row + screen_x] = ((uint32_t)r << 16) | ((uint32_t)g << 8) | (uint32_t)b;
        }
    }
}

void scroll(const BootInfo *boot_info, volatile uint32_t *fb) {
    if (boot_info->height >= 8 && cursor_y + 8 > boot_info->height) {
                uint32_t stride = boot_info->pixels_per_scan_line;
                for (uint32_t row = 0; row + 8 < boot_info->height; row++) {
                    for (uint32_t col = 0; col < boot_info->width; col++) {
                        fb[(uint64_t)row * stride + col] = fb[(uint64_t)(row + 8) * stride + col];
                    }
                }
                for (uint32_t row = boot_info->height - 8; row < boot_info->height; row++) {
                    for (uint32_t col = 0; col < boot_info->width; col++) {
                        fb[(uint64_t)row * stride + col] = 0x00000000u;
                    }
                }
                cursor_y = boot_info->height - 8;
            }
}

void write(const BootInfo *boot_info, const uint8_t font[128][8], const char *text) {
   if (!boot_info || !boot_info->framebuffer_base || !font || !text) {
        return;
   }

   volatile uint32_t *fb = (volatile uint32_t *)(uintptr_t)boot_info->framebuffer_base;

   for (uint32_t i = 0; text[i] !='\0'; i++) {
        uint8_t symbol = (uint8_t)text[i];
        uint32_t glyph = (uint32_t)(symbol & 0x7Fu);

        if (symbol == '\n') {
            cursor_y += 8;
            scroll(boot_info, fb);

            cursor_x = 0;
            continue;
        }
        if (symbol == '\r') {
            cursor_x = 0;
            continue;
        }
        if (cursor_x + 8 > boot_info->width) {
            cursor_y += 8;
            scroll(boot_info, fb); 

            cursor_x = 0;
        }
        
        for (uint8_t row = 0; row < 8; row++) {
            uint64_t y = cursor_y + row;
            if (y >= boot_info->height) {
                break;
            }

            uint64_t row_glyph = (uint64_t)(cursor_y + row) * boot_info->pixels_per_scan_line; 

            uint8_t bits = font[glyph][row];
            
            for (uint8_t col = 0; col < 8; col++) {
                uint64_t x = cursor_x + col; 
                if (x >= boot_info->width) {
                    break;
                }

                if (((bits >> col) & 1u) != 0) {
                    fb[row_glyph + x] = white;
                }
            }
        }
        cursor_x += 8;
   }
}
