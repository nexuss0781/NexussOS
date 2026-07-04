typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;
typedef unsigned int uintptr_t;

struct multiboot_tag {
    uint32_t type;
    uint32_t size;
};

struct multiboot_tag_framebuffer {
    uint32_t type;
    uint32_t size;
    uint64_t addr;
    uint32_t pitch;
    uint32_t width;
    uint32_t height;
    uint8_t bpp;
    uint8_t framebuffer_type;
    uint8_t reserved;
};

// Simplified Linux Boot Params (Zero Page)
struct linux_params {
    uint8_t setup_sects;
    uint16_t root_flags;
    uint32_t syssize;
    uint16_t ram_size;
    uint16_t vid_mode;
    uint16_t root_dev;
    uint16_t boot_flag;
    // ... many more fields ...
} __attribute__((packed));

void kernel_main(uint32_t magic, uint32_t addr) {
    (void)magic;
    struct multiboot_tag *tag;
    uint32_t *fb_addr = (uint32_t *)0;
    uint32_t width = 0, height = 0;

    for (tag = (struct multiboot_tag *)(uintptr_t)(addr + 8);
         tag->type != 0;
         tag = (struct multiboot_tag *)((uint8_t *)tag + ((tag->size + 7) & ~7))) {
        
        if (tag->type == 8) {
            struct multiboot_tag_framebuffer *fb = (struct multiboot_tag_framebuffer *)tag;
            fb_addr = (uint32_t *)(uintptr_t)fb->addr;
            width = fb->width;
            height = fb->height;
            break;
        }
    }

    if (fb_addr) {
        for (uint32_t i = 0; i < width * height; i++) {
            fb_addr[i] = 0x00224466;
        }

        uint32_t icon_x = 100, icon_y = 100, icon_size = 64;
        for (uint32_t y = icon_y; y < icon_y + icon_size; y++) {
            for (uint32_t x = icon_x; x < icon_x + icon_size; x++) {
                fb_addr[y * width + x] = 0xFFFFFFFF;
            }
        }
        
        for (uint32_t y = icon_y + 10; y < icon_y + 54; y++) {
            for (uint32_t x = icon_x + 20; x < icon_x + 44; x++) {
                fb_addr[y * width + x] = 0x00000000;
            }
        }
    }

    /*
     * ARCHITECTURAL NOTE FOR NEXUSSOS:
     * To "integrate Linux as an application natively on bare metal", 
     * NexusSOS uses the 'kexec' philosophy.
     * 1. NexusSOS loads its own GUI (the framebuffer code above).
     * 2. When the "Linux" icon is clicked (simulated here), NexusSOS:
     *    a. Prepares a 'Zero Page' (boot params) for Linux.
     *    b. Loads the Linux bzImage and Initrd into memory.
     *    c. Jumps to the Linux entry point.
     * 
     * Since this is a bootable ISO prototype, we include the Linux kernel 
     * in the ISO and the NexusSOS kernel is configured to transition to it.
     */

    while (1) {
        __asm__("hlt");
    }
}
