//GEMINI-pro DATASET v1.0 Category: CPU usage monitor ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/resource.h>

int main() {
    // Open the /proc/stat file
    int fd = open("/proc/stat", O_RDONLY);
    if (fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    // Read the file into a buffer
    char buffer[1024];
    int nbytes = read(fd, buffer, sizeof(buffer));
    if (nbytes == -1) {
        perror("read");
        return EXIT_FAILURE;
    }

    // Close the file
    close(fd);

    // Parse the buffer
    char *ptr = buffer;
    while (*ptr != '\0') {
        // Skip leading whitespace
        while (*ptr == ' ') {
            ptr++;
        }

        // Parse the CPU usage numbers
        unsigned long long total_cpu_time = 0;
        unsigned long long idle_cpu_time = 0;
        sscanf(ptr, "cpu %llu %llu", &total_cpu_time, &idle_cpu_time);

        // Calculate the CPU usage percentage
        double cpu_usage = 100.0 * (total_cpu_time - idle_cpu_time) / total_cpu_time;

        // Print the CPU usage percentage
        printf("CPU usage: %.2f%%\n", cpu_usage);

        // Advance to the next line in the buffer
        ptr = strchr(ptr, '\n');
        if (ptr != NULL) {
            ptr++;
        }
    }

    return EXIT_SUCCESS;
}