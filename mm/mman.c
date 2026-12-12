/*
 * WORK IN PROGRESS 
 */

#include <stdint.h>
#include "../libs/boot_info.h"
#include "../libs/fb.h"

typedef struct {
    uint32_t Type;
    uint32_t Pad;
    uint64_t PhysicalStart;
    uint64_t VirtualStart;
    uint64_t NumberOfPages;
    uint64_t Attribute;
} desc_t;

void pmm_init(BootInfo *boot_info)
{
    if (!boot_info || !boot_info->mmap_addr || boot_info->mmap_descriptor_size == 0) return;

    uint8_t *ptr = (uint8_t *)(uintptr_t)boot_info->mmap_addr;
    uint8_t *end = ptr + boot_info->mmap_size;

    uint64_t max_addr = 0;
    const uint64_t page_size = 4096ULL;

    while (ptr + boot_info->mmap_descriptor_size <= end) {
        const desc_t *desc = (const desc_t *)ptr;
        uint64_t region_end = desc->PhysicalStart + desc->NumberOfPages * page_size;
        if (region_end > max_addr) max_addr = region_end;
        ptr += boot_info->mmap_descriptor_size;
    }

    uint64_t total_pages = max_addr / page_size;
    uint64_t bitmap_size = (total_pages + 7ULL) / 8ULL;
}
