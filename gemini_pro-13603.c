//GEMINI-pro DATASET v1.0 Category: System boot optimizer ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>

// Dynamic memory manager
void* malloc(size_t size) {
  return 0;
}
void free(void* ptr) {
  return;
}

// System calls
int open(const char* path, int flags) {
  return -1;
}
int read(int fd, void* buf, size_t count) {
  return -1;
}
int write(int fd, const void* buf, size_t count) {
  return -1;
}
int close(int fd) {
  return -1;
}

// Emulated BIOS
int bios_init() {
  return 0;
}
void bios_disable_cache() {
  return;
}
void bios_disable_interrupt() {
  return;
}
void bios_boot_from_disk() {
  return;
}

// Emulated bootloader
int bootloader_main() {
  bios_init();
  bios_disable_cache();
  bios_disable_interrupt();
  bios_boot_from_disk();
  return 0;
}

// Emulated kernel
int kernel_main() {
  int fd = open("/boot/kernel.elf", 0);
  if (fd < 0) {
    return -1;
  }
  void* kernel_base = malloc(1024 * 1024);
  if (kernel_base == 0) {
    return -1;
  }
  int ret = read(fd, kernel_base, 1024 * 1024);
  if (ret < 0) {
    return -1;
  }
  close(fd);
  void (*kernel_entry)() = (void (*)())kernel_base;
  kernel_entry();
  return 0;
}

int main() {
  bootloader_main();
  kernel_main();
  return 0;
}