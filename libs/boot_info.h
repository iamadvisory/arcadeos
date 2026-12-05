#ifndef ARCADEOS_BOOT_INFO_H
#define ARCADEOS_BOOT_INFO_H

#include <stdint.h>

typedef struct {
    uint64_t framebuffer_base;
    uint64_t framebuffer_size;
    uint32_t width;
    uint32_t height;
    uint32_t pixels_per_scan_line;
    uint32_t pixel_format;
    uint64_t mmap_addr;
    uint64_t mmap_size;
    uint64_t mmap_descriptor_size;
    uint32_t mmap_descriptor_ver;
} BootInfo;

#endif
