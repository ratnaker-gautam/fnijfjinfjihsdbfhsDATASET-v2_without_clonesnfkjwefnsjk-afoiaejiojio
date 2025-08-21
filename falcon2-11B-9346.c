//Falcon2-11B DATASET v1.0 Category: RAM usage monitor ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

// Function to check RAM usage
int check_ram_usage() {
    int fd;
    struct stat st;
    char buf[1024];

    // Open /proc/meminfo file
    if ((fd = open("/proc/meminfo", O_RDONLY)) < 0) {
        perror("Failed to open /proc/meminfo");
        return -1;
    }

    // Read /proc/meminfo file contents
    if (read(fd, buf, sizeof(buf)) < 0) {
        perror("Failed to read /proc/meminfo");
        return -1;
    }

    // Close /proc/meminfo file
    if (close(fd) < 0) {
        perror("Failed to close /proc/meminfo");
        return -1;
    }

    // Parse /proc/meminfo contents
    char *ptr = buf;
    while (*ptr!= '\n') {
        if (*ptr == 'MemFree:') {
            ptr += strlen("MemFree:") + 1;
            break;
        }
        ptr++;
    }

    char *endptr;
    long mem_free = strtol(ptr, &endptr, 10);

    // Calculate total RAM usage
    long mem_total = 0;
    ptr = buf;
    while (*ptr!= '\n') {
        if (*ptr == 'MemTotal:') {
            ptr += strlen("MemTotal:") + 1;
            break;
        }
        ptr++;
    }

    if (endptr == ptr) {
        perror("Failed to parse /proc/meminfo");
        return -1;
    }

    mem_total = strtol(ptr, &endptr, 10);

    if (endptr == ptr) {
        perror("Failed to parse /proc/meminfo");
        return -1;
    }

    // Calculate RAM usage percentage
    double ram_usage = (double)mem_free / (double)mem_total * 100;

    // Print RAM usage percentage
    printf("RAM usage: %.2f%%\n", ram_usage);

    return 0;
}

int main() {
    check_ram_usage();
    return 0;
}