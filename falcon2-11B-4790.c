//Falcon2-11B DATASET v1.0 Category: RAM usage monitor ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>
#include <sys/mman.h>

// Function to get the amount of RAM used
int get_ram_usage(void) {
    char buffer[1024];
    FILE *fp;
    int fd;
    ssize_t bytes_read;

    // Open /proc/meminfo file
    fd = open("/proc/meminfo", O_RDONLY);
    if (fd == -1) {
        printf("Error: Unable to open /proc/meminfo file\n");
        exit(1);
    }

    // Read the contents of the file
    bytes_read = read(fd, buffer, sizeof(buffer));
    if (bytes_read == -1) {
        printf("Error: Unable to read from /proc/meminfo file\n");
        exit(1);
    }
    buffer[bytes_read] = '\0';

    // Close the file
    close(fd);

    // Parse the contents to find the value of "MemTotal"
    char* memTotal = strstr(buffer, "MemTotal:");
    if (memTotal == NULL) {
        printf("Error: Unable to find \"MemTotal\" in /proc/meminfo\n");
        exit(1);
    }

    // Convert the string to an integer
    int memTotalValue = atoi(memTotal + strlen("MemTotal:"));

    // Calculate the percentage of RAM used
    int freeRam = memTotalValue - (getpagesize() * getpagesize());
    int totalRam = getpagesize() * getpagesize();
    int ramUsage = (totalRam - freeRam) / totalRam * 100;

    // Print the result
    printf("RAM usage: %.2f%%\n", ramUsage);

    return ramUsage;
}

int main() {
    int ramUsage = get_ram_usage();
    printf("Romeo: %d%%\n", ramUsage);
    printf("Juliet: %d%%\n", ramUsage);
    return 0;
}