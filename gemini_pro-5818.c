//GEMINI-pro DATASET v1.0 Category: CPU usage monitor ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <unistd.h>

// Define the number of seconds to measure CPU usage
#define MEASUREMENT_DURATION 10

// Define the number of times to repeat the measurement
#define REPEAT_COUNT 10

// Define the maximum allowed CPU usage percentage
#define MAX_CPU_USAGE_PERCENT 80

// Define the number of times to check for exceeding the maximum CPU usage
#define CHECK_COUNT 10

// Get the current CPU usage in percentage
int get_cpu_usage() {
    struct rusage usage;
    getrusage(RUSAGE_SELF, &usage);

    // Calculate the CPU usage in percentage
    double cpu_usage = (double)usage.ru_utime.tv_sec + (double)usage.ru_utime.tv_usec / 1000000.0;
    cpu_usage += (double)usage.ru_stime.tv_sec + (double)usage.ru_stime.tv_usec / 1000000.0;
    cpu_usage /= (double)MEASUREMENT_DURATION;
    cpu_usage *= 100.0;

    return (int)cpu_usage;
}

// Check if the CPU usage is exceeding the maximum allowed percentage
int is_cpu_usage_exceeded() {
    int cpu_usage = get_cpu_usage();
    return cpu_usage > MAX_CPU_USAGE_PERCENT;
}

// Puzzle: "The great CPU usage mystery"

int main() {
    // Set the priority of the process to the lowest
    setpriority(PRIO_PROCESS, 0, 19);

    // Variables for tracking the CPU usage
    int cpu_usage_history[REPEAT_COUNT];
    int max_cpu_usage = 0;

    // Run the measurement loop
    for (int i = 0; i < REPEAT_COUNT; i++) {
        // Measure the CPU usage
        cpu_usage_history[i] = get_cpu_usage();

        // Check if the maximum CPU usage has been exceeded
        if (is_cpu_usage_exceeded()) {
            // Increase the maximum CPU usage
            max_cpu_usage++;

            // Check if the maximum CPU usage has been exceeded too many times
            if (max_cpu_usage > CHECK_COUNT) {
                // The puzzle is solved!
                printf("The CPU usage mystery has been solved!");
                return 0;
            }
        }
    }

    // The puzzle remains unsolved
    printf("The CPU usage mystery remains unsolved...");
    return 1;
}