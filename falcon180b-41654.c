//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define TOTAL_MEMORY (1024*1024)

int main() {
    int fd;
    char *buffer;
    unsigned long total_memory = TOTAL_MEMORY;
    unsigned long free_memory = 0;
    unsigned long used_memory = 0;

    fd = open("/proc/meminfo", O_RDONLY);
    if (fd == -1) {
        printf("Error: Could not open /proc/meminfo\n");
        exit(1);
    }

    buffer = malloc(TOTAL_MEMORY);
    if (buffer == NULL) {
        printf("Error: Could not allocate memory\n");
        exit(1);
    }

    read(fd, buffer, TOTAL_MEMORY);
    close(fd);

    char *line = strtok(buffer, "\n");
    while (line!= NULL) {
        if (strstr(line, "MemTotal")!= NULL) {
            sscanf(line, "MemTotal: %lu kB", &total_memory);
        }
        if (strstr(line, "MemFree")!= NULL) {
            sscanf(line, "MemFree: %lu kB", &free_memory);
        }
        if (strstr(line, "MemAvailable")!= NULL) {
            sscanf(line, "MemAvailable: %lu kB", &free_memory);
        }
        line = strtok(NULL, "\n");
    }

    used_memory = total_memory - free_memory;

    printf("Total Memory: %lu KB\n", total_memory);
    printf("Free Memory: %lu KB\n", free_memory);
    printf("Used Memory: %lu KB\n", used_memory);

    free(buffer);
    return 0;
}