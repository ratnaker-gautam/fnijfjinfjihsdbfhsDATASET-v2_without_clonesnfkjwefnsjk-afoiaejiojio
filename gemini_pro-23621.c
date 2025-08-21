//GEMINI-pro DATASET v1.0 Category: CPU usage monitor ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <time.h>

#define BUF_SIZE 1024
#define INTERVAL 1

int main() {
    int fd;
    char buf[BUF_SIZE];
    char *ptr;
    int idle, total;
    float cpu_usage;
    struct stat statbuf;
    time_t prev_time, curr_time;

    // Open the /proc/stat file
    fd = open("/proc/stat", O_RDONLY);
    if (fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    // Read the first line of the file
    if (read(fd, buf, BUF_SIZE) == -1) {
        perror("read");
        return EXIT_FAILURE;
    }

    // Parse the first line of the file
    ptr = strtok(buf, " ");
    while (ptr != NULL) {
        if (strcmp(ptr, "cpu") == 0) {
            ptr = strtok(NULL, " ");
            break;
        }
        ptr = strtok(NULL, " ");
    }

    if (ptr == NULL) {
        fprintf(stderr, "Error parsing /proc/stat\n");
        return EXIT_FAILURE;
    }

    // Get the idle and total CPU times
    idle = atoi(ptr);
    total = atoi(ptr) + atoi(ptr + 1) + atoi(ptr + 2) + atoi(ptr + 3);

    // Get the current time
    prev_time = time(NULL);

    // Loop forever
    while (1) {
        // Get the current time
        curr_time = time(NULL);

        // Read the first line of the file
        if (read(fd, buf, BUF_SIZE) == -1) {
            perror("read");
            return EXIT_FAILURE;
        }

        // Parse the first line of the file
        ptr = strtok(buf, " ");
        while (ptr != NULL) {
            if (strcmp(ptr, "cpu") == 0) {
                ptr = strtok(NULL, " ");
                break;
            }
            ptr = strtok(NULL, " ");
        }

        if (ptr == NULL) {
            fprintf(stderr, "Error parsing /proc/stat\n");
            return EXIT_FAILURE;
        }

        // Get the idle and total CPU times
        idle = atoi(ptr);
        total = atoi(ptr) + atoi(ptr + 1) + atoi(ptr + 2) + atoi(ptr + 3);

        // Calculate the CPU usage
        cpu_usage = 100.0 * (total - idle) / (curr_time - prev_time);

        // Print the CPU usage
        printf("CPU usage: %.2f%%\n", cpu_usage);

        // Sleep for the specified interval
        sleep(INTERVAL);
    }

    // Close the file
    close(fd);

    return EXIT_SUCCESS;
}