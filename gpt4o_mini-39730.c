//GPT-4o-mini DATASET v1.0 Category: CPU usage monitor ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/sysinfo.h>
#include <pthread.h>
#include <signal.h>

#define INTERVAL 1 // Interval in seconds for monitoring CPU usage

volatile sig_atomic_t keep_running = 1;

void handle_signal(int signal) {
    keep_running = 0;
}

void get_cpu_usage(double* cpu_usage) {
    FILE* file;
    char buffer[256];
    long double total_cpu_time = 0.0, idle_cpu_time = 0.0;

    file = fopen("/proc/stat", "r");
    if (file == NULL) {
        perror("Failed to open /proc/stat");
        exit(EXIT_FAILURE);
    }

    if (fgets(buffer, sizeof(buffer), file)) {
        char* token = strtok(buffer, " ");
        int i = 0;
        while (token != NULL) {
            if (i == 1) total_cpu_time += strtoul(token, NULL, 10); // user
            else if (i == 2) total_cpu_time += strtoul(token, NULL, 10); // nice
            else if (i == 3) total_cpu_time += strtoul(token, NULL, 10); // system
            else if (i == 4) idle_cpu_time += strtoul(token, NULL, 10); // idle
            token = strtok(NULL, " ");
            i++;
        }
    }
    fclose(file);

    // Calculate the CPU usage from total and idle times
    double total_time = total_cpu_time + idle_cpu_time;
    if (total_time > 0) {
        *cpu_usage = (total_cpu_time / total_time) * 100;
    } else {
        *cpu_usage = 0;
    }
}

void* monitor_cpu(void* args) {
    double cpu_usage;
    while (keep_running) {
        get_cpu_usage(&cpu_usage);
        printf("Current CPU Usage: %.2f%%\n", cpu_usage);
        fflush(stdout);
        sleep(INTERVAL);
    }
    return NULL;
}

int main() {
    pthread_t monitor_thread;

    // Register signal handler for clean exit
    signal(SIGINT, handle_signal);

    printf("Starting CPU Usage Monitor. Press Ctrl+C to stop.\n");

    // Create a thread to monitor CPU usage
    if (pthread_create(&monitor_thread, NULL, monitor_cpu, NULL) != 0) {
        perror("Failed to create thread");
        return EXIT_FAILURE;
    }

    // Wait for the monitor thread to finish
    pthread_join(monitor_thread, NULL);

    printf("CPU Usage Monitor stopped. Goodbye!\n");
    return EXIT_SUCCESS;
}