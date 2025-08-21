//GEMINI-pro DATASET v1.0 Category: CPU usage monitor ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>

// Define the data structure for the CPU usage information
typedef struct cpu_usage {
    float user;
    float system;
    float idle;
} cpu_usage_t;

// Define the global variables
cpu_usage_t cpu_usage;
int running = 1;

// Define the signal handler
void sigint_handler(int signum) {
    running = 0;
}

// Define the main function
int main() {
    // Register the signal handler
    signal(SIGINT, sigint_handler);

    // Get the initial CPU usage
    get_cpu_usage(&cpu_usage);

    // Print the initial CPU usage
    printf("Initial CPU usage:\n");
    printf("  User: %.2f%%\n", cpu_usage.user);
    printf("  System: %.2f%%\n", cpu_usage.system);
    printf("  Idle: %.2f%%\n", cpu_usage.idle);

    // Loop until the user presses Ctrl+C
    while (running) {
        // Sleep for 1 second
        sleep(1);

        // Get the current CPU usage
        get_cpu_usage(&cpu_usage);

        // Print the current CPU usage
        printf("Current CPU usage:\n");
        printf("  User: %.2f%%\n", cpu_usage.user);
        printf("  System: %.2f%%\n", cpu_usage.system);
        printf("  Idle: %.2f%%\n", cpu_usage.idle);
    }

    // Exit the program
    return 0;
}

// Define the function to get the CPU usage
void get_cpu_usage(cpu_usage_t *cpu_usage) {
    // Get the current time
    clock_t t1 = clock();

    // Sleep for 1 second
    sleep(1);

    // Get the current time again
    clock_t t2 = clock();

    // Calculate the CPU usage
    cpu_usage->user = 100.0 * (t2 - t1) / CLOCKS_PER_SEC;
    cpu_usage->system = 100.0 * (t2 - t1) / CLOCKS_PER_SEC;
    cpu_usage->idle = 100.0 - cpu_usage->user - cpu_usage->system;
}