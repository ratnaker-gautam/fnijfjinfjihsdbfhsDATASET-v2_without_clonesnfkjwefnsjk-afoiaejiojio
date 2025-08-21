//GEMINI-pro DATASET v1.0 Category: RAM usage monitor ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <fcntl.h>
#include <unistd.h>
#include <limits.h>

int main() {
    // Open the /proc/meminfo file
    int fd = open("/proc/meminfo", O_RDONLY);
    if (fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    // Read the file into a buffer
    char buffer[4096];
    ssize_t bytes_read = read(fd, buffer, sizeof(buffer) - 1);
    if (bytes_read == -1) {
        perror("read");
        return EXIT_FAILURE;
    }
    buffer[bytes_read] = '\0';

    // Close the file
    close(fd);

    // Parse the buffer for the MemTotal and MemFree values
    char *mem_total_line = strstr(buffer, "MemTotal:");
    if (mem_total_line == NULL) {
        fprintf(stderr, "MemTotal not found in /proc/meminfo\n");
        return EXIT_FAILURE;
    }
    unsigned long mem_total = strtoul(mem_total_line + strlen("MemTotal:"), NULL, 10);

    char *mem_free_line = strstr(buffer, "MemFree:");
    if (mem_free_line == NULL) {
        fprintf(stderr, "MemFree not found in /proc/meminfo\n");
        return EXIT_FAILURE;
    }
    unsigned long mem_free = strtoul(mem_free_line + strlen("MemFree:"), NULL, 10);

    // Calculate the RAM usage
    unsigned long ram_usage = mem_total - mem_free;

    // Print the RAM usage to the console
    printf("RAM usage: %lu bytes\n", ram_usage);

    return EXIT_SUCCESS;
}