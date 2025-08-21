//GEMINI-pro DATASET v1.0 Category: RAM usage monitor ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <fcntl.h>
#include <errno.h>

#define BUFSIZE 4096

int main() {
    // Open the /proc/meminfo file
    int fd = open("/proc/meminfo", O_RDONLY);
    if (fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    // Read the file into a buffer
    char buf[BUFSIZE];
    ssize_t bytes_read = read(fd, buf, BUFSIZE);
    if (bytes_read == -1) {
        perror("read");
        close(fd);
        return EXIT_FAILURE;
    }

    // Close the file
    close(fd);

    // Parse the buffer for the MemTotal and MemAvailable lines
    char *line = buf;
    while (line != NULL) {
        if (strncmp(line, "MemTotal:", 9) == 0) {
            // Found the MemTotal line
            char *value = strchr(line, ':') + 1;
            unsigned long mem_total = strtoul(value, NULL, 10);

            // Print the MemTotal value
            printf("MemTotal: %lu kB\n", mem_total);
        } else if (strncmp(line, "MemAvailable:", 13) == 0) {
            // Found the MemAvailable line
            char *value = strchr(line, ':') + 1;
            unsigned long mem_available = strtoul(value, NULL, 10);

            // Print the MemAvailable value
            printf("MemAvailable: %lu kB\n", mem_available);
        }

        // Advance to the next line
        line = strchr(line, '\n') + 1;
    }

    return EXIT_SUCCESS;
}