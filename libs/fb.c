#include <stdint.h>
#include "boot_info.h"

void draw_background(const BootInfo *boot_info, uint32_t colour) {
    volatile uint32_t *fb = (volatile uint32_t *)(uintptr_t)boot_info->framebuffer_base;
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
