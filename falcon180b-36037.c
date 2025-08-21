//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/statvfs.h>
#include <unistd.h>
#include <fcntl.h>

#define BUFFER_SIZE 1024

int main() {
    char buffer[BUFFER_SIZE];
    int fd;
    struct statvfs statvfs;

    // Open the file for reading
    fd = open("/proc/meminfo", O_RDONLY);
    if (fd == -1) {
        printf("Error opening file\n");
        exit(1);
    }

    // Read the file into a buffer
    int bytes_read = read(fd, buffer, BUFFER_SIZE);
    if (bytes_read == -1) {
        printf("Error reading file\n");
        exit(1);
    }

    // Close the file
    close(fd);

    // Parse the buffer to get the RAM usage
    char* line = strtok(buffer, "\n");
    while (line!= NULL) {
        if (strstr(line, "MemTotal")!= NULL) {
            sscanf(line, "MemTotal: %d kB", &statvfs.f_blocks);
        } else if (strstr(line, "MemFree")!= NULL) {
            sscanf(line, "MemFree: %d kB", &statvfs.f_bavail);
        } else if (strstr(line, "Buffers")!= NULL) {
            sscanf(line, "Buffers: %d kB", &statvfs.f_bfree);
        } else if (strstr(line, "Cached")!= NULL) {
            sscanf(line, "Cached: %d kB", &statvfs.f_ffree);
        }
        line = strtok(NULL, "\n");
    }

    // Calculate the RAM usage
    int total_ram = statvfs.f_blocks * 1024;
    int free_ram = statvfs.f_bavail * 1024;
    int used_ram = total_ram - free_ram;

    // Print the RAM usage
    printf("Total RAM: %d MB\n", total_ram / (1024 * 1024));
    printf("Free RAM: %d MB\n", free_ram / (1024 * 1024));
    printf("Used RAM: %d MB\n", used_ram / (1024 * 1024));

    return 0;
}