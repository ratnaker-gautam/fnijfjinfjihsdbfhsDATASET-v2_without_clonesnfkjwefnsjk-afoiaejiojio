//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/resource.h>
#include <pthread.h>

// Struct to hold CPU usage data
typedef struct {
    float cpu_percentage;
    int process_id;
} CPUUsage;

// Function to get the CPU usage percentage
float get_cpu_usage(int process_id) {
    FILE* file = fopen("/proc/self/stat", "r");
    char line[1024];
    float cpu_percentage = 0.0;

    if (file!= NULL) {
        while (fgets(line, sizeof(line), file)!= NULL) {
            if (strstr(line, "utime")!= NULL) {
                sscanf(line, "%*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %ld", &cpu_percentage);
                break;
            }
        }
        fclose(file);
    }

    return cpu_percentage;
}

// Function to print the CPU usage data
void print_cpu_usage(CPUUsage* data) {
    printf("Process ID: %d\n", data->process_id);
    printf("CPU Usage: %.2f%%\n", data->cpu_percentage);
}

// Function to run in a separate thread and monitor CPU usage
void* monitor_cpu_usage(void* arg) {
    CPUUsage* data = (CPUUsage*) arg;
    while (1) {
        data->cpu_percentage = get_cpu_usage(data->process_id);
        sleep(1);
    }
    return NULL;
}

int main() {
    int num_processes = 3;
    pthread_t threads[num_processes];
    CPUUsage data[num_processes];

    // Initialize CPU usage data
    for (int i = 0; i < num_processes; i++) {
        data[i].process_id = i + 1;
        data[i].cpu_percentage = 0.0;
    }

    // Create threads to monitor CPU usage
    for (int i = 0; i < num_processes; i++) {
        pthread_create(&threads[i], NULL, monitor_cpu_usage, &data[i]);
    }

    // Wait for threads to finish
    for (int i = 0; i < num_processes; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}