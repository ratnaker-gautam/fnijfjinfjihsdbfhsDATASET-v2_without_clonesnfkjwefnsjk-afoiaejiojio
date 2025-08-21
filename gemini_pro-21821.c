//GEMINI-pro DATASET v1.0 Category: CPU usage monitor ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

int main() {
    // Open the /proc/stat file
    int fd = open("/proc/stat", O_RDONLY);
    if (fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    // Read the file contents into a buffer
    char buffer[1024];
    int nbytes = read(fd, buffer, sizeof(buffer));
    if (nbytes == -1) {
        perror("read");
        return EXIT_FAILURE;
    }

    // Close the file
    close(fd);

    // Parse the buffer to get the CPU usage
    char *line = buffer;
    while (line != NULL) {
        // Get the next line
        line = strchr(line, '\n');
        if (line != NULL) {
            line++;
        }

        // Check if this is the CPU usage line
        if (strncmp(line, "cpu ", 4) == 0) {
            // Get the CPU usage values
            unsigned long long user, nice, system, idle, iowait, irq, softirq, steal;
            sscanf(line, "cpu %llu %llu %llu %llu %llu %llu %llu %llu", &user, &nice, &system, &idle, &iowait, &irq, &softirq, &steal);

            // Calculate the CPU usage percentage
            unsigned long long total = user + nice + system + idle + iowait + irq + softirq + steal;
            double usage = (double)(user + nice + system) / total * 100.0;

            // Print the CPU usage
            printf("CPU Usage: %.2f%%\n", usage);
        }
    }

    return EXIT_SUCCESS;
}