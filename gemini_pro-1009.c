//GEMINI-pro DATASET v1.0 Category: CPU usage monitor ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>

// Initialize global variables
long double prev_total_time = 0;
long double prev_idle_time = 0;

// Get CPU usage
long double get_cpu_usage() {
    // Open file to get CPU statistics
    FILE *file = fopen("/proc/stat", "r");
    if (file == NULL) {
        perror("Error opening /proc/stat");
        exit(1);
    }

    // Read the first line of the file (which contains the CPU statistics)
    char line[1024];
    if (fgets(line, sizeof(line), file) == NULL) {
        perror("Error reading /proc/stat");
        exit(1);
    }
    fclose(file);

    // Parse the CPU statistics
    long double total_time = 0;
    long double idle_time = 0;
    char *ptr = strtok(line, " ");
    while (ptr != NULL) {
        if (strcmp(ptr, "cpu") == 0) {
            // Get the user and system time
            ptr = strtok(NULL, " ");
            long double user_time = strtod(ptr, NULL);
            ptr = strtok(NULL, " ");
            long double system_time = strtod(ptr, NULL);

            // Get the idle time
            ptr = strtok(NULL, " ");
            idle_time = strtod(ptr, NULL);

            // Calculate the total time
            total_time = user_time + system_time + idle_time;

            // Calculate the CPU usage
            long double cpu_usage = (total_time - idle_time) / total_time * 100;

            // Store the previous total and idle time for the next calculation
            prev_total_time = total_time;
            prev_idle_time = idle_time;

            return cpu_usage;
        }
        ptr = strtok(NULL, " ");
    }

    return -1;
}

// Print the CPU usage
void print_cpu_usage() {
    // Get the CPU usage
    long double cpu_usage = get_cpu_usage();
    if (cpu_usage == -1) {
        perror("Error getting CPU usage");
        exit(1);
    }

    // Print the CPU usage
    printf("CPU usage: %.2Lf%%\n", cpu_usage);
}

// Main function
int main() {
    // Print the CPU usage every second
    while (1) {
        print_cpu_usage();
        sleep(1);
    }

    return 0;
}