//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define PROCESS_NAME_LENGTH 20

typedef struct {
    char name[PROCESS_NAME_LENGTH];
    int pid;
    int memory_usage;
} Process;

void get_processes(Process* processes) {
    FILE* file = fopen("/proc/self/status", "r");
    if (file == NULL) {
        printf("Error: Couldn't open /proc/self/status\n");
        exit(1);
    }

    char line[1024];
    while (fgets(line, sizeof(line), file)!= NULL) {
        if (strncmp(line, "Name:", 5) == 0) {
            strncpy(processes->name, line + 6, PROCESS_NAME_LENGTH - 1);
            processes->name[PROCESS_NAME_LENGTH - 1] = '\0';
        } else if (strncmp(line, "Pid:", 4) == 0) {
            processes->pid = atoi(line + 5);
        } else if (strncmp(line, "VmSize:", 8) == 0) {
            processes->memory_usage = atoi(line + 8) / 1024;
        }
    }

    fclose(file);
}

void print_processes(Process* processes, int num_processes) {
    printf("Processes:\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%s (%d) is using %d KB of memory\n", processes[i].name, processes[i].pid, processes[i].memory_usage);
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    int num_processes = 0;

    while (num_processes < MAX_PROCESSES) {
        get_processes(&processes[num_processes]);
        num_processes++;
    }

    print_processes(processes, num_processes);

    return 0;
}