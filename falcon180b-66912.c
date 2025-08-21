//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 1000
#define MAX_PROCESS_NAME_LENGTH 100

typedef struct {
    char name[MAX_PROCESS_NAME_LENGTH];
    int pid;
    int ram_usage;
} Process;

void get_process_info(Process* processes, int num_processes) {
    FILE* file = fopen("/proc/self/status", "r");
    if (file == NULL) {
        printf("Error: Could not open /proc/self/status\n");
        exit(1);
    }

    char line[1024];
    while (fgets(line, sizeof(line), file)!= NULL) {
        if (strncmp(line, "Name:", 5) == 0) {
            strcpy(processes[0].name, line + 6);
        } else if (strncmp(line, "Pid:", 4) == 0) {
            processes[0].pid = atoi(line + 5);
        } else if (strncmp(line, "VmSize:", 7) == 0) {
            processes[0].ram_usage = atoi(line + 8) / 1024;
        }
    }

    fclose(file);
}

void print_processes(Process* processes, int num_processes) {
    printf("Process Name\tPID\tRAM Usage (KB)\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%s\t%d\t%d\n", processes[i].name, processes[i].pid, processes[i].ram_usage);
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    int num_processes = 0;

    while (num_processes < MAX_PROCESSES) {
        get_process_info(processes, num_processes);
        num_processes++;
    }

    print_processes(processes, num_processes);

    return 0;
}