#include <stdint.h>
#include "../libs/boot_info.h"
#include "../libs/fb.h"
#include "fonts/font8x8.h"

extern const uint8_t asm_logo[];
extern const uint8_t asm_pic[];

void kernel_main(const BootInfo *boot_info) 
{ 
    draw_background(boot_info, 0x00000000);
    write(boot_info, font8x8_basic, "=== THIS IS THE ARCADEOS ===\n");
    for (;;) {
        __asm__ volatile("hlt");
    }
}
