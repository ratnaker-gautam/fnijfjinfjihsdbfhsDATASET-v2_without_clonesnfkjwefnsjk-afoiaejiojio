//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 1024

typedef struct process_info {
    int pid;
    char name[16];
    int ram_usage;
} ProcessInfo;

int main() {
    int num_processes = 0;
    ProcessInfo processes[MAX_PROCESSES];

    // Get the number of processes running on the system
    FILE* fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error: Failed to open /proc/self/status\n");
        return 1;
    }

    char line[1024];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (strstr(line, "NumProcs")!= NULL) {
            sscanf(line, "NumProcs: %d", &num_processes);
            break;
        }
    }

    fclose(fp);

    // Read the process information for each running process
    for (int i = 0; i < num_processes; i++) {
        sprintf(processes[i].name, "Process %d", i);
    }

    while (1) {
        // Update the RAM usage for each process
        for (int i = 0; i < num_processes; i++) {
            sprintf(processes[i].name, "Process %d", i);
            fp = fopen("/proc/self/status", "r");
            if (fp == NULL) {
                printf("Error: Failed to open /proc/self/status\n");
                return 1;
            }

            char line[1024];
            while (fgets(line, sizeof(line), fp)!= NULL) {
                if (strstr(line, processes[i].name)!= NULL) {
                    sscanf(line, "%s %d", processes[i].name, &processes[i].ram_usage);
                    break;
                }
            }

            fclose(fp);
        }

        // Print the RAM usage for each process
        printf("Process Name\tRAM Usage (KB)\n");
        for (int i = 0; i < num_processes; i++) {
            printf("%s\t\t%d\n", processes[i].name, processes[i].ram_usage);
        }

        sleep(5);
    }

    return 0;
}