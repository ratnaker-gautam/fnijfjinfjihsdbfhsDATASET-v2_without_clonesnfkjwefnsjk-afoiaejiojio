//GPT-4o-mini DATASET v1.0 Category: CPU usage monitor ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <pthread.h>
#include <sys/sysinfo.h>
#include <fcntl.h>
#include <errno.h>

#define CPU_STAT_FILE "/proc/stat"
#define SLEEP_DURATION 1

typedef struct {
    float usage;
    int run;
    pthread_mutex_t lock;
} CPUUsageMonitor;

void* monitor_cpu_usage(void* arg) {
    CPUUsageMonitor* monitor = (CPUUsageMonitor*)arg;
    char buffer[256];
    unsigned long long idle, total, prev_idle, prev_total;

    // Initialize variables for tracking CPU usage
    idle = total = prev_idle = prev_total = 0;

    while (monitor->run) {
        // Open the /proc/stat file to read CPU stats
        FILE* file = fopen(CPU_STAT_FILE, "r");
        if (!file) {
            perror("Failed to open /proc/stat");
            pthread_exit(NULL);
        }

        // Read the first line for CPU usage stats
        fgets(buffer, sizeof(buffer), file);
        fclose(file);

        unsigned long long user, nice, system, iowait, irq, softirq, steal;
        sscanf(buffer, "cpu %llu %llu %llu %llu %llu %llu %llu %llu", 
               &user, &nice, &system, &iowait, &irq, &softirq, &steal);

        idle = iowait; // idle time 
        total = user + nice + system + iowait + irq + softirq + steal;

        // Calculate usage
        if (prev_total > 0) {
            unsigned long long total_diff = total - prev_total;
            unsigned long long idle_diff = idle - prev_idle;
            float usage = 100.0 * (total_diff - idle_diff) / total_diff;

            pthread_mutex_lock(&monitor->lock);
            monitor->usage = usage;
            pthread_mutex_unlock(&monitor->lock);
        }

        prev_idle = idle;
        prev_total = total;

        // Sleep before next reading
        sleep(SLEEP_DURATION);
    }

    return NULL;
}

void display_usage(CPUUsageMonitor* monitor) {
    while (monitor->run) {
        pthread_mutex_lock(&monitor->lock);
        printf("Current CPU Usage: %.2f%%\n", monitor->usage);
        pthread_mutex_unlock(&monitor->lock);
        sleep(SLEEP_DURATION);
    }
}

int main() {
    CPUUsageMonitor monitor;
    monitor.usage = 0.0;
    monitor.run = 1;
    pthread_mutex_init(&monitor.lock, NULL);

    pthread_t cpu_thread, display_thread;
    
    // Create threads for monitoring and displaying CPU usage
    pthread_create(&cpu_thread, NULL, monitor_cpu_usage, &monitor);
    pthread_create(&display_thread, NULL, (void* (*)(void*))display_usage, &monitor);

    // Run for a specified duration (e.g., 10 seconds)
    sleep(10);
    
    // Stop the monitoring and display threads
    monitor.run = 0;
    pthread_join(cpu_thread, NULL);
    pthread_join(display_thread, NULL);

    pthread_mutex_destroy(&monitor.lock);
    
    return 0;
}