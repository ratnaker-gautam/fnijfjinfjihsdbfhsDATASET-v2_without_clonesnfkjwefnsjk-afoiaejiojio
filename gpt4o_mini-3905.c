//GPT-4o-mini DATASET v1.0 Category: CPU usage monitor ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <pthread.h>
#include <sys/sysinfo.h>

#define MAX_CPUS 128
#define REFRESH_INTERVAL 1 // in seconds

typedef struct {
    int cpu_id;
    double usage;
} cpu_usage_t;

cpu_usage_t cpu_usage[MAX_CPUS];
int cpu_count;

// Function to get the number of available CPUs
void get_cpu_count() {
    cpu_count = sysconf(_SC_NPROCESSORS_ONLN);
    if (cpu_count < 1 || cpu_count > MAX_CPUS) {
        fprintf(stderr, "Error: Unable to obtain the CPU count.\n");
        exit(EXIT_FAILURE);
    }
}

// Function to calculate CPU usage
void* calculate_cpu_usage(void* arg) {
    while (1) {
        FILE* fp;
        char buffer[256];
        unsigned long idle, total, prev_idle, prev_total;
        unsigned long utime, ntime, stime, itime, iowtime, irqtime, softirqtime, stealtime;

        // Reset previous values
        prev_total = 0;
        prev_idle = 0;

        // Read /proc/stat for CPU usage
        fp = fopen("/proc/stat", "r");
        if (fp == NULL) {
            perror("Failed to open /proc/stat");
            pthread_exit(NULL);
        }

        for (int i = 0; i < cpu_count; ++i) {
            fgets(buffer, sizeof(buffer), fp);
            if (i == 0) {
                sscanf(buffer, "cpu %lu %lu %lu %lu %lu %lu %lu %lu", 
                        &utime, &ntime, &stime, &idle, &iowtime, 
                        &irqtime, &softirqtime, &stealtime);
                total = utime + ntime + stime + idle + iowtime + irqtime + softirqtime + stealtime;
                cpu_usage[i].usage = 100.0 * (total - idle - prev_total) / (total - prev_idle);
                
                prev_total = total;
                prev_idle = idle;
            } else {
                // Skip the next CPU lines (cpu0, cpu1, ...)
                continue;
            }
        }

        fclose(fp);
        sleep(REFRESH_INTERVAL);
    }
}

// Function to display CPU usage
void display_cpu_usage() {
    printf("\nCPU Usage Monitor:\n");
    printf("-------------------\n");
    printf("CPU ID   | Usage(%%)\n");
    printf("-------------------\n");

    for (int i = 0; i < cpu_count; ++i) {
        printf("CPU %2d   | %6.2f\n", i, cpu_usage[i].usage);
    }

    printf("-------------------\n");
}

// Clean exit and resource release
void cleanup() {
    printf("Terminating CPU usage monitor...\n");
    exit(EXIT_SUCCESS);
}

int main() {
    get_cpu_count();
    
    pthread_t cpu_thread;

    // Create a thread to calculate CPU usage
    if (pthread_create(&cpu_thread, NULL, calculate_cpu_usage, NULL) != 0) {
        fprintf(stderr, "Error: Unable to create CPU usage thread.\n");
        exit(EXIT_FAILURE);
    }

    // Main loop to display CPU usage
    while (1) {
        display_cpu_usage();
        sleep(REFRESH_INTERVAL);
    }

    // Cleanup on exit (though we never reach here)
    cleanup();

    return 0;
}