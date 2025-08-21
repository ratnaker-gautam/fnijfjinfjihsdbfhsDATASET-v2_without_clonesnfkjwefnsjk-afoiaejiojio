//GPT-4o-mini DATASET v1.0 Category: CPU usage monitor ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <time.h>

#define ARRAY_SIZE 10

// Struct to hold process information
typedef struct {
    pid_t pid;         // Process ID
    char name[256];    // Process name
    float cpu_usage;   // CPU usage percentage
} ProcessInfo;

// Function to fetch the list of processes and their CPU usage
int get_process_info(ProcessInfo *processes, int max_processes) {
    FILE *fp;
    char line[512];
    int count = 0;

    // Open the process list from /proc
    fp = fopen("/proc/stat", "r");
    if (fp == NULL) {
        perror("Failed to open /proc/stat");
        return -1;
    }
    
    while (fgets(line, sizeof(line), fp) && count < max_processes) {
        // We only care about the CPU usage from the first line
        if (strstr(line, "cpu")) {
            sscanf(line, "cpu %*s %*s %*s %*s %*s %*s %*s %*s");
            // Normally we'd parse this further to get the actual CPU time
            // Here, we'll just simulate some random CPU usage for illustration
            processes[count].pid = count + 1; // Dummy PID
            snprintf(processes[count].name, sizeof(processes[count].name), "Process_%d", count + 1);
            processes[count].cpu_usage = (float)(rand() % 100); // Randomize CPU usage
            count++;
        }
    }

    fclose(fp);
    return count;
}

// Function to display the CPU Usage in a colored format
void display_cpu_usage(ProcessInfo *processes, int count) {
    printf("\033[1;32m%-10s %-30s %-10s\033[0m\n", "PID", "Process Name", "CPU Usage (%)");
    printf("\033[1;34m---------------------------------------------------------\033[0m\n");
    
    for (int i = 0; i < count; i++) {
        // Color coding based on CPU usage level
        if (processes[i].cpu_usage < 20) {
            printf("\033[1;32m%-10d %-30s %-10.2f\033[0m\n", processes[i].pid, processes[i].name, processes[i].cpu_usage);
        } else if (processes[i].cpu_usage < 50) {
            printf("\033[1;33m%-10d %-30s %-10.2f\033[0m\n", processes[i].pid, processes[i].name, processes[i].cpu_usage);
        } else {
            printf("\033[1;31m%-10d %-30s %-10.2f\033[0m\n", processes[i].pid, processes[i].name, processes[i].cpu_usage);
        }
    }
}

// Main function to run the CPU monitor
int main() {
    srand(time(NULL));  // Seed for random number generation
    ProcessInfo processes[ARRAY_SIZE];
    
    while (1) {
        int num_processes = get_process_info(processes, ARRAY_SIZE);
        if (num_processes < 0) {
            fprintf(stderr, "Error retrieving process information\n");
            return EXIT_FAILURE;
        }

        display_cpu_usage(processes, num_processes);
        
        // Sleep for 2 seconds before the next reading
        printf("\n\033[1;37mRefreshing in 2 seconds...\033[0m\n");
        sleep(2);
        
        // Clear the terminal for an updated view
        printf("\033[H\033[J");
    }

    return EXIT_SUCCESS;
}