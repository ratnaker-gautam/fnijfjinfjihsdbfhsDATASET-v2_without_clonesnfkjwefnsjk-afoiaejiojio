//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <unistd.h>

#define MAX_PROCESSES 1024
#define INTERVAL 5

// Function to get the CPU usage
float get_cpu_usage(int process_id) {
    FILE* file = fopen("/proc/stat", "r");
    if (!file) {
        printf("Error opening /proc/stat\n");
        exit(1);
    }

    char line[1024];
    while (fgets(line, sizeof(line), file)!= NULL) {
        if (strstr(line, "cpu")!= NULL) {
            char* token = strtok(line, " ");
            int cpu_id = atoi(token);
            if (cpu_id == 0) { // Total CPU usage
                break;
            }
        }
    }

    rewind(file);
    while (fgets(line, sizeof(line), file)!= NULL) {
        if (strstr(line, "cpu")!= NULL) {
            char* token = strtok(line, " ");
            int cpu_id = atoi(token);
            if (cpu_id == process_id) { // CPU usage for specific process
                break;
            }
        }
    }

    float cpu_usage = 0;
    sscanf(line, "%*s %*s %*s %*s %*s %f", &cpu_usage);

    fclose(file);
    return cpu_usage;
}

int main() {
    int process_ids[MAX_PROCESSES];
    int num_processes = 0;

    // Get list of running processes
    FILE* file = fopen("/proc/self/task/", "r");
    if (!file) {
        printf("Error opening /proc/self/task/\n");
        exit(1);
    }

    char line[1024];
    while (fgets(line, sizeof(line), file)!= NULL) {
        int pid = atoi(line);
        if (num_processes >= MAX_PROCESSES) {
            break;
        }
        process_ids[num_processes++] = pid;
    }

    fclose(file);

    // Monitor CPU usage
    while (1) {
        for (int i = 0; i < num_processes; i++) {
            float cpu_usage = get_cpu_usage(process_ids[i]);
            printf("%d: %.2f%%\n", process_ids[i], cpu_usage);
        }
        sleep(INTERVAL);
    }

    return 0;
}