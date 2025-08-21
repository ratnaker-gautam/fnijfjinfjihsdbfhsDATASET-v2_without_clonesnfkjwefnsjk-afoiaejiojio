//GEMINI-pro DATASET v1.0 Category: RAM usage monitor ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>

#define BUFSIZE 4096

int main() {
    int fd;
    char buf[BUFSIZE];
    struct stat st;
    int total_ram = 0;
    int free_ram = 0;
    int buffers_ram = 0;
    int cached_ram = 0;

    // Open /proc/meminfo
    fd = open("/proc/meminfo", O_RDONLY);
    if (fd == -1) {
        perror("open");
        return 1;
    }

    // Read /proc/meminfo into a buffer
    ssize_t bytes_read = read(fd, buf, BUFSIZE);
    if (bytes_read == -1) {
        perror("read");
        return 1;
    }

    // Close /proc/meminfo
    close(fd);

    // Parse /proc/meminfo
    char *line;
    char *key;
    char *value;
    while ((line = strsep(&buf, "\n")) != NULL) {
        key = strtok(line, ":");
        value = strtok(NULL, ":");
        if (key && value) {
            // Parse the key-value pair
            if (!strcmp(key, "MemTotal")) {
                total_ram = atoi(value);
            } else if (!strcmp(key, "MemFree")) {
                free_ram = atoi(value);
            } else if (!strcmp(key, "Buffers")) {
                buffers_ram = atoi(value);
            } else if (!strcmp(key, "Cached")) {
                cached_ram = atoi(value);
            }
        }
    }

    // Calculate used RAM
    int used_ram = total_ram - free_ram - buffers_ram - cached_ram;

    // Print RAM usage
    printf("Total RAM: %d MB\n", total_ram / 1024);
    printf("Free RAM: %d MB\n", free_ram / 1024);
    printf("Buffers RAM: %d MB\n", buffers_ram / 1024);
    printf("Cached RAM: %d MB\n", cached_ram / 1024);
    printf("Used RAM: %d MB\n", used_ram / 1024);

    return 0;
}