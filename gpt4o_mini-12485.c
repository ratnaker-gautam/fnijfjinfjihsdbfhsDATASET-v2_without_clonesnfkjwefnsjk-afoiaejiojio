//GPT-4o-mini DATASET v1.0 Category: CPU usage monitor ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/sysinfo.h>
#include <time.h>
#include <pthread.h>

#define MAX_CPUS 64
#define UPDATE_INTERVAL 1

typedef struct {
    int cpu_id;
    double usage;
} cpu_usage_t;

cpu_usage_t cpu_usage[MAX_CPUS];
int num_cpus;

// Function to calculate CPU usage
void *calculate_cpu_usage(void *arg) {
    FILE *file;
    char buffer[256];
    long prev_total = 0, prev_idle = 0;

    int cpu_id = *(int *)arg;
    char cpu_file[64];

    sprintf(cpu_file, "/proc/stat");

    while (1) {
        file = fopen(cpu_file, "r");
        if (file == NULL) {
            perror("Failed to open /proc/stat");
            pthread_exit(NULL);
        }

        // Read CPU lines
        long user, nice, system, idle, iowait, irq, softirq, steal, guest, guest_nice;
        fscanf(file, "cpu%d %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld\n", &cpu_id, &user, &nice, &system, &idle, &iowait, &irq, &softirq, &steal, &guest, &guest_nice);

        long total = user + nice + system + idle + iowait + irq + softirq + steal;

        // Calculate the CPU usage
        if (prev_total > 0) {
            long total_delta = total - prev_total;
            long idle_delta = idle - prev_idle;
            double usage = 100.0 * (total_delta - idle_delta) / total_delta;

            cpu_usage[cpu_id].usage = usage;
        }

        prev_total = total;
        prev_idle = idle;

        fclose(file);
        sleep(UPDATE_INTERVAL);
    }

    pthread_exit(NULL);
}

// Function to display CPU usage
void display_cpu_usage() {
    printf("\nCPU Usage Monitor\n");
    printf("===============================\n");
    printf("CPU ID | Usage Percentage\n");
    printf("===============================\n");
    
    for (int i = 0; i < num_cpus; i++) {
        printf("CPU %2d  | %6.2f%%\n", cpu_usage[i].cpu_id, cpu_usage[i].usage);
    }
    printf("===============================\n");
}

int main() {
    // Determine number of CPUs
    num_cpus = sysconf(_SC_NPROCESSORS_ONLN);
    if (num_cpus < 1 || num_cpus > MAX_CPUS) {
        fprintf(stderr, "Error: Invalid number of CPUs detected.\n");
        exit(EXIT_FAILURE);
    }

    // Initialize CPU usage data
    for (int i = 0; i < num_cpus; i++) {
        cpu_usage[i].cpu_id = i;
        cpu_usage[i].usage = 0.0;
    }

    pthread_t threads[MAX_CPUS];

    // Create threads for each CPU
    for (int i = 0; i < num_cpus; i++) {
        if (pthread_create(&threads[i], NULL, calculate_cpu_usage, (void *)&cpu_usage[i].cpu_id) != 0) {
            fprintf(stderr, "Error: Failed to create thread for CPU %d\n", i);
            exit(EXIT_FAILURE);
        }
    }

    // Main loop to display usage
    while (1) {
        display_cpu_usage();
        sleep(UPDATE_INTERVAL);
    }

    // Cleanup (unreachable in this case, but good practice)
    for (int i = 0; i < num_cpus; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}