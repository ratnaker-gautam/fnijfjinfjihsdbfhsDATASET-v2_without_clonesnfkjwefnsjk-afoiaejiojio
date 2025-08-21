//GEMINI-pro DATASET v1.0 Category: CPU usage monitor ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <dirent.h>
#include <sys/sysinfo.h>
#include <signal.h>

#define MAX_CPU_COUNT 1024

static volatile sig_atomic_t keep_running = 1;

static void signal_handler(int signum) {
    keep_running = 0;
}

int main(int argc, char *argv[]) {
    // Register the signal handler
    signal(SIGINT, signal_handler);

    // Open the /proc/stat file
    int fd = open("/proc/stat", O_RDONLY);
    if (fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    // Read the contents of the file
    char buf[4096];
    int len = read(fd, buf, sizeof(buf) - 1);
    if (len == -1) {
        perror("read");
        close(fd);
        return EXIT_FAILURE;
    }

    // Close the file
    close(fd);

    // Parse the contents of the file
    char *line = NULL;
    int cpu_count = 0;
    int total_idle = 0;
    int total_nonidle = 0;
    char *ptr = strtok(buf, "\n");
    while (ptr != NULL) {
        if (strncmp(ptr, "cpu", 3) == 0) {
            // Parse the CPU line
            int cpu_num = atoi(ptr + 3);
            if (cpu_num < 0 || cpu_num >= MAX_CPU_COUNT) {
                fprintf(stderr, "Error: Invalid CPU number: %d\n", cpu_num);
                return EXIT_FAILURE;
            }

            // Get the idle time
            int idle_time = atoi(strtok(NULL, " "));

            // Get the non-idle time
            int nonidle_time = atoi(strtok(NULL, " "));

            // Update the totals
            total_idle += idle_time;
            total_nonidle += nonidle_time;

            // Increment the CPU count
            cpu_count++;
        }
        ptr = strtok(NULL, "\n");
    }

    // Calculate the CPU usage
    float cpu_usage = (float)total_nonidle / (float)(total_idle + total_nonidle) * 100.0;

    // Print the CPU usage
    printf("CPU usage: %.2f%%\n", cpu_usage);

    // Keep running until the user presses Ctrl+C
    while (keep_running) {
        // Sleep for 1 second
        sleep(1);

        // Read the contents of the /proc/stat file
        fd = open("/proc/stat", O_RDONLY);
        if (fd == -1) {
            perror("open");
            return EXIT_FAILURE;
        }

        len = read(fd, buf, sizeof(buf) - 1);
        if (len == -1) {
            perror("read");
            close(fd);
            return EXIT_FAILURE;
        }

        // Close the file
        close(fd);

        // Parse the contents of the file
        line = NULL;
        total_idle = 0;
        total_nonidle = 0;
        ptr = strtok(buf, "\n");
        while (ptr != NULL) {
            if (strncmp(ptr, "cpu", 3) == 0) {
                // Parse the CPU line
                ptr += 3;
                int cpu_num = atoi(ptr);
                if (cpu_num < 0 || cpu_num >= MAX_CPU_COUNT) {
                    fprintf(stderr, "Error: Invalid CPU number: %d\n", cpu_num);
                    return EXIT_FAILURE;
                }

                // Get the idle time
                int idle_time = atoi(strtok(NULL, " "));

                // Get the non-idle time
                int nonidle_time = atoi(strtok(NULL, " "));

                // Update the totals
                total_idle += idle_time;
                total_nonidle += nonidle_time;
            }
            ptr = strtok(NULL, "\n");
        }

        // Calculate the CPU usage
        cpu_usage = (float)total_nonidle / (float)(total_idle + total_nonidle) * 100.0;

        // Print the CPU usage
        printf("CPU usage: %.2f%%\n", cpu_usage);
    }

    return EXIT_SUCCESS;
}