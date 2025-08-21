//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PROCESSES 100

struct process {
    int pid;
    char name[16];
    int cpu_time;
    int memory_usage;
};

int get_process_info(int pid, char *name, int *cpu_time, int *memory_usage) {
    char path[20];
    sprintf(path, "/proc/%d", pid);
    FILE *file = fopen(path, "r");
    if (file == NULL) {
        return -1;
    }
    char line[80];
    while (fgets(line, sizeof(line), file)!= NULL) {
        if (strncmp(line, "name:", 5) == 0) {
            strcpy(name, line + 6);
        } else if (strncmp(line, "cpu_time:", 9) == 0) {
            *cpu_time = atoi(line + 9);
        } else if (strncmp(line, "memory_usage:", 14) == 0) {
            *memory_usage = atoi(line + 14);
        }
    }
    fclose(file);
    return 0;
}

int compare_processes(const void *a, const void *b) {
    struct process *process_a = (struct process *)a;
    struct process *process_b = (struct process *)b;
    if (process_a->cpu_time > process_b->cpu_time) {
        return -1;
    } else if (process_a->cpu_time < process_b->cpu_time) {
        return 1;
    } else {
        if (process_a->memory_usage > process_b->memory_usage) {
            return -1;
        } else if (process_a->memory_usage < process_b->memory_usage) {
            return 1;
        } else {
            return 0;
        }
    }
}

int main() {
    int num_processes = 0;
    struct process *processes = NULL;
    int i;
    for (i = 1; i <= MAX_PROCESSES; i++) {
        char name[16];
        int cpu_time, memory_usage;
        if (get_process_info(i, name, &cpu_time, &memory_usage) == 0) {
            if (num_processes >= MAX_PROCESSES) {
                printf("Maximum number of processes reached.\n");
                break;
            }
            processes = realloc(processes, sizeof(struct process) * ++num_processes);
            strcpy(processes[num_processes - 1].name, name);
            processes[num_processes - 1].pid = i;
            processes[num_processes - 1].cpu_time = cpu_time;
            processes[num_processes - 1].memory_usage = memory_usage;
        }
    }
    qsort(processes, num_processes, sizeof(struct process), compare_processes);
    for (i = 0; i < num_processes; i++) {
        printf("%d %s %d %d\n", processes[i].pid, processes[i].name, processes[i].cpu_time, processes[i].memory_usage);
    }
    free(processes);
    return 0;
}