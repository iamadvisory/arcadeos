#include <stdint.h>
#include "../libs/boot_info.h"
#include "../libs/fb.h"

extern const uint8_t asm_logo[];

void kernel_main(const BootInfo *boot_info) { 
    draw_background(boot_info, 0x00000000);
    draw_rgba_pic_at(boot_info, asm_logo, 512, 512, 0, 0);

    for (;;) {
        __asm__ volatile("hlt");
    }
}
