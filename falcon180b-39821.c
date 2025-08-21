//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME 50

typedef struct {
    char name[MAX_PROCESS_NAME];
    int pid;
    int memory_usage;
} Process;

int get_process_memory_usage(int pid, int *memory_usage) {
    char filename[20];
    sprintf(filename, "/proc/%d/statm", pid);

    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return -1;
    }

    int value;
    fscanf(file, "%d", &value);
    *memory_usage = value;

    fclose(file);
    return 0;
}

int compare_processes(const void *a, const void *b) {
    int result = strcmp(((Process *)a)->name, ((Process *)b)->name);
    if (result == 0) {
        result = ((Process *)a)->pid - ((Process *)b)->pid;
    }
    return result;
}

int main() {
    Process processes[MAX_PROCESSES];
    int num_processes = 0;

    char filename[20];
    sprintf(filename, "/proc/self/status");

    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Could not open /proc/self/status\n");
        return 1;
    }

    char line[100];
    while (fgets(line, sizeof(line), file)!= NULL) {
        if (strncmp(line, "Name:", 5) == 0) {
            strcpy(processes[num_processes].name, line + 6);
        } else if (strncmp(line, "Pid:", 4) == 0) {
            processes[num_processes].pid = atoi(line + 5);
        } else if (strncmp(line, "VmSize:", 8) == 0) {
            processes[num_processes].memory_usage = atoi(line + 8);
            num_processes++;
        }
    }

    fclose(file);

    qsort(processes, num_processes, sizeof(Process), compare_processes);

    printf("Process Name\tPID\tMemory Usage (KB)\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%-50s\t%d\t\t%d\n", processes[i].name, processes[i].pid, processes[i].memory_usage);
    }

    return 0;
}