//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 1024

typedef struct {
    int pid;
    char name[32];
    int cpu_usage;
    int memory_usage;
} process_t;

void update_processes(process_t* processes) {
    FILE* fp = fopen("/proc/stat", "r");
    if (fp == NULL) {
        printf("Error: Could not open /proc/stat\n");
        exit(1);
    }

    char line[1024];
    fgets(line, sizeof(line), fp);
    fclose(fp);

    int total_cpu_time = 0;
    int total_processes = 0;

    sscanf(line, "cpu %d %d %d %d", &total_cpu_time, &total_processes, NULL, NULL);

    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error: Could not open /proc/self/status\n");
        exit(1);
    }

    char name[32];
    int pid = 0;
    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (sscanf(line, "Name: %31s", name) == 1) {
            pid = atoi(strrchr(name, '/') + 1);
            break;
        }
    }
    fclose(fp);

    process_t* current_process = NULL;
    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (processes[i].pid == pid) {
            current_process = &processes[i];
            break;
        }
    }

    if (current_process == NULL) {
        printf("Error: Could not find process with PID %d\n", pid);
        exit(1);
    }

    current_process->cpu_usage = total_cpu_time / total_processes;
    current_process->memory_usage = 0; // TODO: implement memory usage

    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (processes[i].pid > 0) {
            printf("%d: %s (CPU: %d%%, Memory: %d KB)\n", processes[i].pid, processes[i].name, processes[i].cpu_usage, processes[i].memory_usage / 1024);
        }
    }
}

int main() {
    process_t processes[MAX_PROCESSES];
    memset(processes, 0, sizeof(processes));

    while (1) {
        update_processes(processes);
        sleep(1);
    }

    return 0;
}