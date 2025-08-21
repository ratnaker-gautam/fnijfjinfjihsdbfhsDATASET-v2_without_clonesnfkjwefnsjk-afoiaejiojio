//GPT-4o-mini DATASET v1.0 Category: CPU usage monitor ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/sysinfo.h>
#include <signal.h>
#include <pthread.h>

#define MAX_CPUS 128
#define BUFFER_SIZE 256
#define SAMPLE_INTERVAL 1
#define CPU_STATS_FILE "/proc/stat"

volatile sig_atomic_t keep_running = 1;

void handle_signal(int signal) {
    keep_running = 0;
}

typedef struct {
    int cpu_id;
    double usage;
    double idle_time;
} CpuUsage;

void *monitor_cpu_usage(void *arg) {
    CpuUsage *cpu_usage_data = (CpuUsage *)arg;

    while (keep_running) {
        FILE *fp = fopen(CPU_STATS_FILE, "r");
        if (fp == NULL) {
            perror("Unable to open /proc/stat");
            exit(EXIT_FAILURE);
        }

        char buffer[BUFFER_SIZE];
        double total_time = 0.0;
        double total_idle = 0.0;

        // Read CPU statistics
        while (fgets(buffer, sizeof(buffer), fp) != NULL) {
            if (strncmp(buffer, "cpu", 3) == 0) {
                sscanf(buffer, "cpu%d %lf %lf %lf %lf", 
                    &cpu_usage_data[cpu_usage_data->cpu_id].cpu_id,
                    &cpu_usage_data[cpu_usage_data->cpu_id].usage,
                    &cpu_usage_data[cpu_usage_data->cpu_id].idle_time,
                    &total_time, &total_idle);

                total_time = cpu_usage_data[cpu_usage_data->cpu_id].usage + cpu_usage_data[cpu_usage_data->cpu_id].idle_time;
                total_idle = cpu_usage_data[cpu_usage_data->cpu_id].idle_time;

                break;  // Process only the first CPU line
            }
        }
        fclose(fp);

        // Calculate CPU usage percentage
        cpu_usage_data[cpu_usage_data->cpu_id].usage = ((total_time - total_idle) / total_time) * 100.0;
        printf("CPU ID: %d, Usage: %.2f%%\n", cpu_usage_data[cpu_usage_data->cpu_id].cpu_id, cpu_usage_data[cpu_usage_data->cpu_id].usage);
        
        sleep(SAMPLE_INTERVAL);
    }
    return NULL;
}

int main() {
    signal(SIGINT, handle_signal);

    CpuUsage cpu_usage_data[MAX_CPUS] = {0};

    pthread_t threads[MAX_CPUS];

    // Create threads for each CPU core
    int num_cpus = sysconf(_SC_NPROCESSORS_ONLN);
    for (int i = 0; i < num_cpus; i++) {
        cpu_usage_data[i].cpu_id = i;
        if (pthread_create(&threads[i], NULL, monitor_cpu_usage, (void*)&cpu_usage_data[i]) != 0) {
            perror("Failed to create thread");
            exit(EXIT_FAILURE);
        }
    }

    // Join threads
    for (int i = 0; i < num_cpus; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}