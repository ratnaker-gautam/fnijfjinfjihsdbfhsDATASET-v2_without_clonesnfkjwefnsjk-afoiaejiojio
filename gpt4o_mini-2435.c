//GPT-4o-mini DATASET v1.0 Category: RAM usage monitor ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_PROCESS 256

typedef struct {
    int pid;
    char name[256];
    long rss; // Resident Set Size in KB
} ProcessInfo;

void getMemoryUsage(ProcessInfo *processes, int *count) {
    FILE *file;
    char line[256];
    int idx = 0;

    // Open the /proc/meminfo file to gather memory info
    file = fopen("/proc/meminfo", "r");
    if (file == NULL) {
        perror("Failed to open meminfo");
        exit(EXIT_FAILURE);
    }
    
    while (fgets(line, sizeof(line), file) && idx < MAX_PROCESS) {
        if (strstr(line, "MemTotal:")) {
            printf("Total Memory: %s", line + 10); // Shift pointer to get the value
        }
        if (strstr(line, "MemAvailable:")) {
            printf("Available Memory: %s", line + 14); // Shift pointer to get the value
        }
    }
    fclose(file);

    // Open the /proc directory to gather memory usage for each process
    for (int pid = 1; pid < MAX_PROCESS; pid++) {
        char path[256];
        sprintf(path, "/proc/%d/status", pid);
        FILE *procFile = fopen(path, "r");
        
        if (procFile) {
            // Read process name and RSS
            while (fgets(line, sizeof(line), procFile)) {
                if (strstr(line, "Name:")) {
                    sscanf(line, "Name:\t%s", processes[idx].name);
                }
                if (strstr(line, "VmRSS:")) {
                    sscanf(line, "VmRSS:\t%ld", &processes[idx].rss);
                    processes[idx].pid = pid;
                    idx++;
                }
            }
            fclose(procFile);
        }
    }
    
    *count = idx;
}

void displayMemoryUsage(ProcessInfo *processes, int count) {
    printf("\nMemory Usage by Process:\n");
    printf("%-10s %-30s %-15s\n", "PID", "Process Name", "RSS (KB)");
    printf("---------------------------------------------------------\n");
    
    for (int i = 0; i < count; i++) {
        printf("%-10d %-30s %-15ld\n", processes[i].pid, processes[i].name, processes[i].rss);
    }
}

int main() {
    ProcessInfo processes[MAX_PROCESS];
    int count = 0;

    while (1) {
        system("clear"); // Clears the terminal for fresh output
        getMemoryUsage(processes, &count);
        displayMemoryUsage(processes, count);
        printf("\nPress Ctrl+C to exit...\n");
        sleep(5); // Update every 5 seconds
    }

    return 0;
}