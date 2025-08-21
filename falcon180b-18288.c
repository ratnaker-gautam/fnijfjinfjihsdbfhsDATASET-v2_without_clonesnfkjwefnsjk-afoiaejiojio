//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100

typedef struct {
    char name[16];
    int pid;
    int ram_usage;
} process_t;

void get_processes(process_t *processes) {
    FILE *file = fopen("/proc/self/status", "r");
    if (file == NULL) {
        printf("Error opening /proc/self/status\n");
        exit(1);
    }

    char line[256];
    while (fgets(line, sizeof(line), file)!= NULL) {
        if (strncmp(line, "Name:", 5) == 0) {
            strncpy(processes[0].name, line + 6, sizeof(processes[0].name) - 1);
            processes[0].name[sizeof(processes[0].name) - 1] = '\0';
        } else if (strncmp(line, "Pid:", 4) == 0) {
            processes[0].pid = atoi(line + 5);
        } else if (strncmp(line, "VmSize:", 7) == 0) {
            processes[0].ram_usage = atoi(line + 8) / 1024;
        }
    }

    fclose(file);
}

void print_processes(process_t *processes, int num_processes) {
    printf("Process\tPID\tRAM Usage (KB)\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%-16s\t%d\t%d\n", processes[i].name, processes[i].pid, processes[i].ram_usage);
    }
}

int main() {
    process_t processes[MAX_PROCESSES];
    int num_processes = 0;

    while (num_processes < MAX_PROCESSES) {
        get_processes(processes);
        num_processes = 0;

        for (int i = 0; i < MAX_PROCESSES; i++) {
            if (processes[i].pid > 0) {
                num_processes++;
            }
        }
    }

    print_processes(processes, num_processes);

    return 0;
}