/* 
 * arcadeos/kernel/kernel.c
 *
 * Copyright (C) 2026 iamadvisory
 */

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <limine.h>
#include <flanterm.h>
#include <fb.h>
#include "kprint.h"

struct limine_framebuffer_request fb_request = {
    .id = LIMINE_FRAMEBUFFER_REQUEST_ID,
    .revision = 0,
    .response = 0
};

struct limine_framebuffer *fb;

void kernel_main() 
{
    if (fb_request.response != 0 && fb_request.response->framebuffer_count > 0) {
        struct limine_framebuffer *fb = fb_request.response->framebuffers[0];
        struct flanterm_context * c = flanterm_fb_init(NULL, NULL, fb->address, fb->width, fb->height, fb->pitch, fb->red_mask_size, fb->red_mask_shift, fb->green_mask_size, fb->green_mask_shift, fb->blue_mask_size, fb->blue_mask_shift, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, 0, 0, 0, 0, 0, 0, 0, true);

        kprint_set_ctx(c);
        kprint("Hello, ArcadeOS!\r\n");
        kprint("\r\n");
        kprint("A Turing machine is a mathematical model of computation that reads and writes symbols on a tape, following a set of rules.\r\n Though simple and idealized, it can perform any computation that a modern computer can, given enough time and memory.\r\n");
    }

    for (;;) {
        __asm__ volatile("hlt");
    }
}
