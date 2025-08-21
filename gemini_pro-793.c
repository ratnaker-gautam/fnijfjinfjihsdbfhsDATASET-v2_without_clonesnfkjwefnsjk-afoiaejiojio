//GEMINI-pro DATASET v1.0 Category: RAM usage monitor ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>

#define PAGE_SIZE 4096

static uint64_t get_ram_usage(void) {
  int fd;
  uint64_t ram_usage = 0;
  char buf[PAGE_SIZE];

  fd = open("/proc/meminfo", O_RDONLY);
  if (fd == -1) {
    perror("open");
    return 0;
  }

  while (read(fd, buf, PAGE_SIZE) > 0) {
    char *p = buf;

    while (*p) {
      if (!strncmp(p, "MemTotal:", 8)) {
        p += 8;
        while (*p == ' ') {
          p++;
        }
        sscanf(p, "%llu", &ram_usage);
        break;
      }

      p++;
    }
  }

  close(fd);

  return ram_usage;
}

int main(void) {
  uint64_t ram_usage;

  while (1) {
    ram_usage = get_ram_usage();
    printf("RAM usage: %llu kB\n", ram_usage / 1024);
    sleep(1);
  }

  return 0;
}