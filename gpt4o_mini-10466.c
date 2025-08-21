//GPT-4o-mini DATASET v1.0 Category: CPU usage monitor ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>

#define BUFFER_SIZE 256
#define INTERVAL 1
#define CPU_USAGE_HISTORY 10

typedef struct {
    double usage[CPU_USAGE_HISTORY];
    int index;
} CpuUsageHistory;

void* monitor_cpu_usage(void* arg);
double calculate_cpu_usage(const char* prev_line, const char* curr_line);

int main() {
    pthread_t cpu_thread;
    CpuUsageHistory cpu_usage_history = { .index = 0 };

    // Start the CPU monitoring thread
    if (pthread_create(&cpu_thread, NULL, monitor_cpu_usage, (void*)&cpu_usage_history)) {
        fprintf(stderr, "Error creating thread\n");
        return 1;
    }

    // Continue main execution
    while (1) {
        // Display the history of CPU usage
        printf("\nCPU Usage History:\n");
        for (int i = 0; i < CPU_USAGE_HISTORY; i++) {
            printf("Usage [%d]: %.2f%%\n", i, cpu_usage_history.usage[i]);
        }
        sleep(INTERVAL);
    }

    // Cleanup and exit
    pthread_join(cpu_thread, NULL); // Ensuring the thread completes
    return 0;
}

void* monitor_cpu_usage(void* arg) {
    CpuUsageHistory* cpu_history = (CpuUsageHistory*)arg;
    char prev_buffer[BUFFER_SIZE], curr_buffer[BUFFER_SIZE];
    FILE* stat_file;

    // Initialize previous CPU line
    stat_file = fopen("/proc/stat", "r");
    if (stat_file == NULL) {
        perror("Error opening /proc/stat");
        exit(1);
    }
    fgets(prev_buffer, sizeof(prev_buffer), stat_file);
    fclose(stat_file);

    while (1) {
        // Read the current CPU line
        stat_file = fopen("/proc/stat", "r");
        if (stat_file == NULL) {
            perror("Error opening /proc/stat");
            exit(1);
        }
        fgets(curr_buffer, sizeof(curr_buffer), stat_file);
        fclose(stat_file);

        // Calculate CPU usage
        double usage = calculate_cpu_usage(prev_buffer, curr_buffer);

        // Store the CPU usage in the history
        cpu_history->usage[cpu_history->index % CPU_USAGE_HISTORY] = usage;
        cpu_history->index++;

        // Update the previous buffer with the current buffer for the next calculation
        strncpy(prev_buffer, curr_buffer, BUFFER_SIZE);

        // Sleep before the next read
        sleep(INTERVAL);
    }
    return NULL;
}

double calculate_cpu_usage(const char* prev_line, const char* curr_line) {
    long prev_idle, prev_total, curr_idle, curr_total;

    // Parse previous CPU line
    sscanf(prev_line, "cpu  %*s %*s %*s %ld %*s %*s %*s %*s", &prev_idle);
    prev_total = atol(prev_line + strlen("cpu  xx xx xx ")); // Summing the previous total

    // Parse current CPU line
    sscanf(curr_line, "cpu  %*s %*s %*s %ld %*s %*s %*s %*s", &curr_idle);
    curr_total = atol(curr_line + strlen("cpu  xx xx xx ")); // Summing the current total

    // Calculate the differences
    long total_diff = curr_total - prev_total;
    long idle_diff = curr_idle - prev_idle;

    // Compute CPU usage percentage
    if (total_diff == 0) return 0; // To prevent division by zero
    return (1.0 - (double)idle_diff / total_diff) * 100.0;
}