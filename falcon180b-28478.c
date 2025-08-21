//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100

typedef struct {
    int pid;
    char command[64];
    unsigned long long int ram_usage;
} process_info;

void get_processes(process_info* processes) {
    FILE* file = fopen("/proc/self/status", "r");
    if (file == NULL) {
        printf("Failed to open /proc/self/status\n");
        exit(1);
    }

    char line[1024];
    while (fgets(line, sizeof(line), file)!= NULL) {
        if (strncmp(line, "VmSize:", 8) == 0) {
            sscanf(line, "VmSize: %llu kB", &processes[0].ram_usage);
        } else if (strncmp(line, "Name:", 5) == 0) {
            strncpy(processes[0].command, line + 7, sizeof(processes[0].command) - 1);
            processes[0].command[sizeof(processes[0].command) - 1] = '\0';
        }
    }

    fclose(file);
}

void print_processes(process_info* processes, int num_processes) {
    printf("Process ID\t\tCommand\tRAM Usage (KB)\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t\t%s\t\t%llu\n", processes[i].pid, processes[i].command, processes[i].ram_usage);
    }
}

int main() {
    process_info processes[MAX_PROCESSES];
    int num_processes = 0;

    while (num_processes < MAX_PROCESSES) {
        get_processes(processes);
        num_processes = 0;

        for (int i = 0; i < MAX_PROCESSES; i++) {
            if (processes[i].ram_usage > 0) {
                processes[num_processes] = processes[i];
                num_processes++;
            }
        }
    }

    print_processes(processes, num_processes);

    return 0;
}