//GEMINI-pro DATASET v1.0 Category: CPU usage monitor ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>

// Define the number of seconds to monitor CPU usage
#define MONITOR_SECONDS 10

// Get the current time in microseconds
unsigned long long get_time_us() {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return tv.tv_sec * 1000000 + tv.tv_usec;
}

// Get the CPU usage in percentage
float get_cpu_usage() {
    // Get the current time
    unsigned long long start_time = get_time_us();

    // Get the CPU time used by the current process
    clock_t start_cpu_time = clock();

    // Sleep for a specified number of seconds
    sleep(MONITOR_SECONDS);

    // Get the end time
    unsigned long long end_time = get_time_us();

    // Get the end CPU time used by the current process
    clock_t end_cpu_time = clock();

    // Calculate the CPU usage in percentage
    float cpu_usage = ((float)(end_cpu_time - start_cpu_time) /
                       (float)(end_time - start_time)) * 100.0;

    // Return the CPU usage
    return cpu_usage;
}

// Main function
int main() {
    // Get the CPU usage
    float cpu_usage = get_cpu_usage();

    // Print the CPU usage
    printf("CPU usage: %.2f%%\n", cpu_usage);

    // Return 0
    return 0;
}