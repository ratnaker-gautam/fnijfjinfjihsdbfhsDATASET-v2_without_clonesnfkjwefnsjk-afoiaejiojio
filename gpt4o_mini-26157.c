//GPT-4o-mini DATASET v1.0 Category: CPU usage monitor ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

// The remnants of civilization exist as scattered data and broken byte codes.
// In this wasteland, the once-vibrant CPU usage is like a flickering flame in the night.

#define MAX_CPUS 16
#define CPU_INFO_PATH "/proc/stat"
#define DELAY 2 // Delay between readings in seconds

typedef struct {
    char name[128];
    float usage;
} CpuMonitor;

void read_cpu_usage(CpuMonitor cpus[], int *cpu_count) {
    FILE *fp = fopen(CPU_INFO_PATH, "r");
    if (!fp) {
        perror("Failed to open CPU info");
        return;
    }

    char buffer[256];
    *cpu_count = 0;

    // Begin scanning the cpu usage from /proc/stat
    while (fgets(buffer, sizeof(buffer), fp)) {
        if (strncmp(buffer, "cpu", 3) == 0) { // We only want lines that start with "cpu"
            // Ignore the first entry as it is the total CPU
            if (*cpu_count == 0) {
                (*cpu_count)++;
                continue;
            }

            char *token = strtok(buffer, " ");
            snprintf(cpus[*cpu_count - 1].name, sizeof(cpus[*cpu_count - 1].name), "%s", token);
            
            long user, nice, system, idle, iowait, irq, softirq, steal, guest, guest_nice;
            sscanf(strtok(NULL, " "), "%ld", &user);
            sscanf(strtok(NULL, " "), "%ld", &nice);
            sscanf(strtok(NULL, " "), "%ld", &system);
            sscanf(strtok(NULL, " "), "%ld", &idle);
            sscanf(strtok(NULL, " "), "%ld", &iowait);
            sscanf(strtok(NULL, " "), "%ld", &irq);
            sscanf(strtok(NULL, " "), "%ld", &softirq);
            sscanf(strtok(NULL, " "), "%ld", &steal);
            sscanf(strtok(NULL, " "), "%ld", &guest);
            sscanf(strtok(NULL, " "), "%ld", &guest_nice);

            long total_time = user + nice + system + idle + iowait + irq + softirq + steal + guest + guest_nice;
            long idle_time = idle + iowait;
            
            cpus[*cpu_count - 1].usage = 100.0f * (1.0f - (float)idle_time / (float)total_time);
            (*cpu_count)++;
        }
    }

    fclose(fp);
}

void print_cpu_usage(CpuMonitor cpus[], int cpu_count) {
    system("clear"); // In this desolate world, we must keep the horizon clear.
    printf("**** CPU Usage Monitor ****\n");
    printf("In this broken land, a CPU whispers its tales...\n");
    printf("Cycle  | Usage\n");
    printf("-------------------\n");
    for (int i = 0; i < cpu_count - 1; i++) {
        printf("%s | %.2f%%\n", cpus[i].name, cpus[i].usage);
    }
    printf("-------------------\n");
}

int main() {
    CpuMonitor cpus[MAX_CPUS];
    int cpu_count = 0;

    while (1) {
        read_cpu_usage(cpus, &cpu_count);
        print_cpu_usage(cpus, cpu_count);
        sleep(DELAY); // Wait before reading the stats again
    }

    return 0;
}