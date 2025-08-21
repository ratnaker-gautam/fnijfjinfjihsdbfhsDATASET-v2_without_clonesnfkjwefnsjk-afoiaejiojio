//GEMINI-pro DATASET v1.0 Category: CPU usage monitor ; Style: inquisitive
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

    // Read the first line of the file
    char line[1024];
    if (read(fd, line, sizeof(line)) == -1) {
        perror("read");
        close(fd);
        return EXIT_FAILURE;
    }

    // Close the file
    close(fd);

    // Parse the first line of the file
    char *ptr = strtok(line, " ");
    if (ptr == NULL) {
        fprintf(stderr, "Error parsing /proc/stat\n");
        return EXIT_FAILURE;
    }

    // Skip the "cpu" string
    ptr = strtok(NULL, " ");
    if (ptr == NULL) {
        fprintf(stderr, "Error parsing /proc/stat\n");
        return EXIT_FAILURE;
    }

    // Get the user, nice, system, idle, and iowait times
    unsigned long long user, nice, system, idle, iowait;
    sscanf(ptr, "%llu %llu %llu %llu %llu", &user, &nice, &system, &idle, &iowait);

    // Calculate the total CPU time
    unsigned long long total = user + nice + system + idle + iowait;

    // Calculate the CPU usage
    double usage = (double)(user + nice + system) / total * 100.0;

    // Print the CPU usage
    printf("CPU usage: %.1f%%\n", usage);

    return EXIT_SUCCESS;
}