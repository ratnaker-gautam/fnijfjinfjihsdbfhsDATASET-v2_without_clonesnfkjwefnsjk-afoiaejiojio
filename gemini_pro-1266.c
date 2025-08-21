//GEMINI-pro DATASET v1.0 Category: CPU usage monitor ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/resource.h>

// Define the number of seconds to run the program
#define RUN_TIME 10

// Define the number of times to sample the CPU usage
#define SAMPLE_COUNT 100

// Define the maximum CPU usage threshold
#define MAX_CPU_USAGE 90

// Get the current CPU usage
double get_cpu_usage() {
    struct rusage usage;
    getrusage(RUSAGE_SELF, &usage);
    return (double) usage.ru_utime.tv_sec + (double) usage.ru_utime.tv_usec / 1000000;
}

// Print the CPU usage
void print_cpu_usage(double cpu_usage) {
    printf("CPU usage: %.2f%%\n", cpu_usage);
}

// Main function
int main() {
    // Start the program timer
    struct timeval start_time;
    gettimeofday(&start_time, NULL);

    // Sample the CPU usage every second
    for (int i = 0; i < SAMPLE_COUNT; i++) {
        // Get the current CPU usage
        double cpu_usage = get_cpu_usage();

        // Print the CPU usage
        print_cpu_usage(cpu_usage);

        // Check if the CPU usage has exceeded the threshold
        if (cpu_usage > MAX_CPU_USAGE) {
            printf("WARNING: CPU usage has exceeded the threshold of %d%%\n", MAX_CPU_USAGE);
        }

        // Sleep for one second
        sleep(1);
    }

    // Stop the program timer
    struct timeval end_time;
    gettimeofday(&end_time, NULL);

    // Calculate the total run time
    double run_time = (end_time.tv_sec - start_time.tv_sec) + (end_time.tv_usec - start_time.tv_usec) / 1000000.0;

    // Print the total run time
    printf("Total run time: %.2f seconds\n", run_time);

    return 0;
}