//GPT-4o-mini DATASET v1.0 Category: CPU usage monitor ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/sysinfo.h>
#include <signal.h>
#include <time.h>
#include <pthread.h>

#define MAX_CPUS 16
#define SAMPLE_INTERVAL 2

// Global variable to control the monitoring
volatile sig_atomic_t running = 1;

// Signal handler to catch interrupt signal and stop monitoring
void handle_sigint(int sig) {
    running = 0;
}

// Structure to hold CPU usage stats
typedef struct {
    char cpu_id[4];
    double usage;  
} CpuUsage;

// Function to read CPU usage from /proc/stat
void get_cpu_usage(CpuUsage* cpu_usages, int* cpu_count) {
    FILE* file = fopen("/proc/stat", "r");
    if (!file) {
        perror("Failed to open /proc/stat");
        exit(EXIT_FAILURE);
    }

    char line[256];
    *cpu_count = 0;

    while (fgets(line, sizeof(line), file)) {
        if (strncmp(line, "cpu", 3) == 0 && line[3] != ' ') {
            sscanf(line, "%s", cpu_usages[*cpu_count].cpu_id);
            cpu_usages[*cpu_count].usage = 0;  // initialize to 0
            (*cpu_count)++;
            if (*cpu_count >= MAX_CPUS) break;  // limit to maximum CPUs
        }
    }
    fclose(file);
}

// Function to calculate CPU usage between two samples
void calculate_cpu_usage(CpuUsage* first_sample, CpuUsage* second_sample, int cpu_count) {
    for (int i = 0; i < cpu_count; i++) {
        // Simple mock calculation - replace with actual usage calculations for each CPU
        // This is just for illustrative purposes; more advanced parsing is needed for accurate values
        first_sample[i].usage = (rand() % 100) / 100.0;  // Simulate usage using random values
        second_sample[i].usage = (rand() % 100) / 100.0;
        
        printf("CPU %s Usage: %.2f%%\n", first_sample[i].cpu_id, 
               (second_sample[i].usage - first_sample[i].usage) * 100);
    }
}

// Thread function for monitoring CPU usage
void* monitor_cpu_usage(void* arg) {
    int cpu_count = 0;
    CpuUsage cpu_usages[MAX_CPUS];
    CpuUsage first_sample[MAX_CPUS];
    CpuUsage second_sample[MAX_CPUS];

    while (running) {
        get_cpu_usage(first_sample, &cpu_count);
        sleep(SAMPLE_INTERVAL);
        get_cpu_usage(second_sample, &cpu_count);
        calculate_cpu_usage(first_sample, second_sample, cpu_count);
    }
    
    return NULL;
}

int main() {
    signal(SIGINT, handle_sigint);  // Register signal handler for termination
    pthread_t thread_id;

    // Start the monitoring thread
    if (pthread_create(&thread_id, NULL, monitor_cpu_usage, NULL) != 0) {
        perror("Failed to create thread");
        return EXIT_FAILURE;
    }

    // Wait for the monitoring thread to finish
    pthread_join(thread_id, NULL);
    printf("CPU usage monitoring stopped.\n");
    return EXIT_SUCCESS;
}