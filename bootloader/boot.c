/*** 
 * ArcadeOS bootloader 
***/

#include "../uefi/uefi.h"
#include "../libs/boot_info.h"
#include <stdint.h>

// ELF64 defines and structs
#define ELFMAG      "\177ELF"
#define SELFMAG     4
#define EI_CLASS    4       /* file class byte index */
#define ELFCLASS64  2       /* 64-bit objects */
#define EI_DATA     5       /* data encoding byte index */
#define ELFDATA2LSB 1       /* 2's complement, little endian */
#define ET_EXEC     2       /* executable file */
#define PT_LOAD     1       /* loadable program segment */
#ifdef __x86_64__
#define EM_MACH     62      /* AMD x86-64 architecture */
#endif
#ifdef __aarch64__
#define EM_MACH     183     /* ARM aarch64 architecture */
#endif

typedef struct {
    uint8_t  e_ident[16];   /* magic number and other info */
    uint16_t e_type;        /* object file type */
    uint16_t e_machine;     /* architecture */
    uint32_t e_version;     /* object file version */
    uint64_t e_entry;       /* entry point virtual address */
    uint64_t e_phoff;       /* program header table file offset */
    uint64_t e_shoff;       /* pection header table file offset */
    uint32_t e_flags;       /* processor-specific flags */
    uint16_t e_ehsize;      /* ELF header size in bytes */
    uint16_t e_phentsize;   /* program header table entry size */
    uint16_t e_phnum;       /* program header table entry count */
    uint16_t e_shentsize;   /* section header table entry size */
    uint16_t e_shnum;       /* section header table entry count */
    uint16_t e_shstrndx;    /* section header string table index */
} Elf64_Ehdr;

typedef struct {
    uint32_t p_type;        /* segment type */
    uint32_t p_flags;       /* segment flags */
    uint64_t p_offset;      /* segment file offset */
    uint64_t p_vaddr;       /* segment virtual address */
    uint64_t p_paddr;       /* segment physical address */
    uint64_t p_filesz;      /* segment size in file */
    uint64_t p_memsz;       /* segment size in memory */
    uint64_t p_align;       /* segment alignment */
} Elf64_Phdr;

// load an ELF executable
int main(int argc, char **argv) {
    (void)argc;
    (void)argv;
    FILE *f;
    char *buff;
    long int size;
    Elf64_Ehdr *elf;
    Elf64_Phdr *phdr;
    uintptr_t entry;
    int i;
    // GOP
    efi_guid_t gop_guid = EFI_GRAPHICS_OUTPUT_PROTOCOL_GUID;
    efi_gop_t *gop = NULL;
    efi_status_t status = BS->LocateProtocol(&gop_guid, NULL, (void **)&gop);
    
    
    BootInfo info = {0};

    if (!EFI_ERROR(status) && gop && gop->Mode && gop->Mode->Information) {
        info.framebuffer_base = (uint64_t)gop->Mode->FrameBufferBase;
        info.framebuffer_size = (uint64_t)gop->Mode->FrameBufferSize;
        info.width = gop->Mode->Information->HorizontalResolution;
        info.height = gop->Mode->Information->VerticalResolution;
        info.pixels_per_scan_line = gop->Mode->Information->PixelsPerScanLine;
        info.pixel_format = (uint32_t)gop->Mode->Information->PixelFormat;
     }

    printf("=== ARCADEOS BOOTLOADER ===\n");

    // load the file
    printf("[BOOT] Opening the kernel file...\n");
    if((f = fopen("\\EFI\\ArcadeOS\\kernel.elf", "r"))) {
        fseek(f, 0, SEEK_END);
        size = ftell(f);
        printf("[BOOT] Kernel size is: %li\n", size);
        fseek(f, 0, SEEK_SET);
        buff = malloc(size + 1);
        if(!buff) {
            fprintf(stderr, "[ERR] Unable to allocate memory!\n");
            return 1;
        }
        if (fread(buff, (size_t)size, 1, f) != 1) {
            printf("[ERR] Failed to read kernel!\n");
            fclose(f);
            free(buff);
            return 1;
        }
        fclose(f);
    } else {
        fprintf(stderr, "[ERR] Unable to open file!\n");
        return 0;
    }

    elf = (Elf64_Ehdr *)buff;
    if(!memcmp(elf->e_ident, ELFMAG, SELFMAG) &&
        elf->e_ident[EI_CLASS] == ELFCLASS64 &&
        elf->e_ident[EI_DATA] == ELFDATA2LSB &&
        elf->e_type == ET_EXEC &&
        elf->e_machine == EM_MACH &&                
        elf->e_phnum > 0) { 
            for(phdr = (Elf64_Phdr *)(buff + elf->e_phoff), i = 0;
                i < elf->e_phnum;
                i++, phdr = (Elf64_Phdr *)((uint8_t *)phdr + elf->e_phentsize)) {
                    if(phdr->p_type == PT_LOAD) {
                        printf("ELF segment %p %d bytes (bss %d bytes)\n", phdr->p_vaddr, phdr->p_filesz,
                            phdr->p_memsz - phdr->p_filesz);
                        memcpy((void*)phdr->p_vaddr, buff + phdr->p_offset, phdr->p_filesz);
                        memset((void*)(phdr->p_vaddr + phdr->p_filesz), 0, phdr->p_memsz - phdr->p_filesz);
                    }
                }
            entry = elf->e_entry;
    } else {
        fprintf(stderr, "[ERR] Not a valid ELF executable for this architecture!\n");
        return 0;
    }

    free(buff);

    printf("Kernel start in: ");
    for (int sec = 1; sec <= 3; sec++) {
        printf("%d... ", sec);
        fflush(stdout);
        BS->Stall(1000000ULL);
    }
    printf("\n");

    // get memoty map
    efi_memory_descriptor_t *mmap = NULL;
    uintn_t mmap_size = 0;
    uintn_t map_key = 0;
    uintn_t descriptor_size = 0;
    uint32_t descriptor_ver = 0;
    uintn_t buffer_capacity = 0;

    if (BS->GetMemoryMap != NULL) {
        BS->GetMemoryMap(&mmap_size, NULL, &map_key, &descriptor_size, &descriptor_ver);

        buffer_capacity = mmap_size + 2 * descriptor_size;
        mmap = malloc(buffer_capacity);
        if (!mmap) {
            fprintf(stderr, "[ERR] Unable to allocate memory map!\n");
            return 1;
        }

        mmap_size = buffer_capacity;
        
        status = BS->GetMemoryMap(&mmap_size, mmap, &map_key, &descriptor_size, &descriptor_ver);
        if (EFI_ERROR(status)) {
            fprintf(stderr, "[ERR] GetMemoryMap failed!\n");
            return 1;
        }

        info.mmap_addr = (uint64_t)(uintptr_t)mmap;
        info.mmap_size = (uint64_t)mmap_size;
        info.mmap_descriptor_size = (uint64_t)descriptor_size;
        info.mmap_descriptor_ver = descriptor_ver;
    }

    printf("[BOOT] ELF entry point %p\n", (void *)(uintptr_t)entry);

    // exit UEFI boot services
    status = BS->ExitBootServices(IM, map_key);
    if (EFI_ERROR(status) && mmap != NULL) {
        mmap_size = buffer_capacity;
        status = BS->GetMemoryMap(&mmap_size, mmap, &map_key, &descriptor_size, &descriptor_ver);
        if (!EFI_ERROR(status)) {
            info.mmap_size = (uint64_t)mmap_size;
            info.mmap_size = (uint64_t)mmap_size;
            info.mmap_descriptor_size = (uint64_t)descriptor_size;
            info.mmap_descriptor_ver = descriptor_ver;
            status = BS->ExitBootServices(IM, map_key);
        }
    }

    // execute the kernel
    typedef void (* __attribute__((sysv_abi)) kernel_entry_t)(const BootInfo *);
    kernel_entry_t kentry = (kernel_entry_t)(uintptr_t)entry;
    kentry(&info);

    for (;;) {
#if defined(__x86_64__) || defined(__i386__)
        __asm__ volatile ("cli; hlt");
#endif
    }

    return 0;
}
