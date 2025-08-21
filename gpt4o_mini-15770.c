//GPT-4o-mini DATASET v1.0 Category: CPU usage monitor ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <ctype.h>
#include <pthread.h>
#include <time.h>

#define CPU_COUNT 4 // Change this to the number of CPU cores or more for scaling
#define SAMPLE_INTERVAL 1 // Sample every 1 second
#define LOG_FILE "cpu_usage.log"

typedef struct {
    int cpu_id;
    long prev_idle;
    long prev_total;
} CPUUsage;

void log_cpu_usage(CPUUsage *cpu_usage, int count);
void *monitor_cpu(void *arg);
void parse_cpu_stats(long *idle, long *total);
void write_log(const char *message);

int main() {
    pthread_t threads[CPU_COUNT];
    CPUUsage cpu_usages[CPU_COUNT];

    // Initialize the CPU usage structures
    for (int i = 0; i < CPU_COUNT; i++) {
        cpu_usages[i].cpu_id = i;
        cpu_usages[i].prev_idle = 0;
        cpu_usages[i].prev_total = 0;
    }

    // Create a thread for each CPU
    for (int i = 0; i < CPU_COUNT; i++) {
        if (pthread_create(&threads[i], NULL, monitor_cpu, (void *)&cpu_usages[i])) {
            fprintf(stderr, "Error creating thread for CPU %d\n", i);
            return EXIT_FAILURE;
        }
    }

    // Wait for the threads to finish (they won't, in this case)
    for (int i = 0; i < CPU_COUNT; i++) {
        pthread_join(threads[i], NULL);
    }

    return EXIT_SUCCESS;
}

void *monitor_cpu(void *arg) {
    CPUUsage *cpu_usage = (CPUUsage *)arg;

    while (1) {
        sleep(SAMPLE_INTERVAL);
        long idle, total;
        parse_cpu_stats(&idle, &total);

        long idle_diff = idle - cpu_usage->prev_idle;
        long total_diff = total - cpu_usage->prev_total;
        
        if (total_diff > 0) {
            double usage = 100.0 * (1 - (double)idle_diff / total_diff);
            char log_message[256];
            snprintf(log_message, sizeof(log_message), "CPU %d Usage: %.2f%%\n", cpu_usage->cpu_id, usage);
            write_log(log_message);
        }

        cpu_usage->prev_idle = idle;
        cpu_usage->prev_total = total;
    }

    return NULL;
}

void parse_cpu_stats(long *idle, long *total) {
    FILE *fp = fopen("/proc/stat", "r");
    if (!fp) {
        perror("Failed to open /proc/stat");
        exit(EXIT_FAILURE);
    }

    char line[256];
    if (fgets(line, sizeof(line), fp) != NULL) {
        char *token = strtok(line, " ");
        for (int i = 0; i < 3; i++) { // Skip the first token "cpu"
            token = strtok(NULL, " ");
        }

        long user = strtol(token, NULL, 10);
        token = strtok(NULL, " ");
        long nice = strtol(token, NULL, 10);
        token = strtok(NULL, " ");
        long system = strtol(token, NULL, 10);
        token = strtok(NULL, " ");
        long idle_val = strtol(token, NULL, 10);
        token = strtok(NULL, " ");
        long iowait = strtol(token, NULL, 10);
        token = strtok(NULL, " ");
        long irq = strtol(token, NULL, 10);
        token = strtok(NULL, " ");
        long softirq = strtol(token, NULL, 10);

        *idle = idle_val + iowait;
        *total = user + nice + system + *idle + irq + softirq;
    }

    fclose(fp);
}

void write_log(const char *message) {
    FILE *logfile = fopen(LOG_FILE, "a");
    if (!logfile) {
        perror("Failed to open log file");
        exit(EXIT_FAILURE);
    }
    fprintf(logfile, "%s", message);
    fclose(logfile);
}