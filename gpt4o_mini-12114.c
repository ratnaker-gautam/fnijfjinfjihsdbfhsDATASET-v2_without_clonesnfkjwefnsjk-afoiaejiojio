//GPT-4o-mini DATASET v1.0 Category: RAM usage monitor ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_PROCESSES 1024

typedef struct {
    int pid;
    char name[256];
    size_t memoryUsage; // In kilobytes
} ProcessInfo;

void parseMemoryUsage(ProcessInfo *processes, int *count) {
    FILE *fp;
    char path[256];
    snprintf(path, sizeof(path), "/proc/%d/status", *count);
    fp = fopen(path, "r");
    if (fp == NULL) {
        return;
    }

    while (fgets(path, sizeof(path), fp)) {
        // Check for process name
        if (strstr(path, "Name:")) {
            sscanf(path, "Name:\t%s", processes[*count].name);
        }
        // Check for VmSize line
        if (strstr(path, "VmSize:")) {
            sscanf(path, "VmSize:\t%zu", &processes[*count].memoryUsage);
            processes[*count].memoryUsage /= 1024; // Convert to MB
            (*count)++;
            break; // Only need the first found process info
        }
    }
    fclose(fp);
}

void displayProcessMemoryUsage(ProcessInfo *processes, int count) {
    printf("\n%-10s %-25s %-20s\n", "PID", "Process Name", "Memory Usage (MB)");
    printf("-------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-10d %-25s %-20zu\n", processes[i].pid, processes[i].name, processes[i].memoryUsage);
    }
}

void monitorMemoryUsage() {
    int count = 0;
    ProcessInfo processes[MAX_PROCESSES];
    while (1) {
        count = 0;
        for (int pid = 1; pid < MAX_PROCESSES; pid++) {
            // Get the name of the process from /proc
            char procPath[256];
            snprintf(procPath, sizeof(procPath), "/proc/%d", pid);
            if (access(procPath, F_OK) == 0) {
                processes[count].pid = pid;
                parseMemoryUsage(processes, &count);
            }
        }

        // Display the memory usage information
        displayProcessMemoryUsage(processes, count);
        sleep(5); // Refresh every 5 seconds
    }
}

int main() {
    printf("Starting RAM Usage Monitor...\n");
    monitorMemoryUsage();
    return 0;
}