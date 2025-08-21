//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 1024
#define MAX_PROCESS_NAME_LENGTH 64

typedef struct process {
    char name[MAX_PROCESS_NAME_LENGTH];
    int pid;
    int memory_usage;
} Process;

Process *processes = NULL;
int num_processes = 0;

void add_process(Process *process) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: max number of processes reached\n");
        return;
    }

    strcpy(processes[num_processes].name, process->name);
    processes[num_processes].pid = process->pid;
    processes[num_processes].memory_usage = process->memory_usage;

    num_processes++;
}

void update_process_memory_usage(int pid, int new_memory_usage) {
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            processes[i].memory_usage = new_memory_usage;
            break;
        }
    }
}

void print_processes() {
    printf("Processes:\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%s (PID %d, memory usage %d)\n", processes[i].name, processes[i].pid, processes[i].memory_usage);
    }
}

int main() {
    processes = (Process *)malloc(MAX_PROCESSES * sizeof(Process));
    if (processes == NULL) {
        printf("Error: could not allocate memory for process list\n");
        return 1;
    }

    num_processes = 0;

    while (1) {
        FILE *fp;
        char line[1024];
        char *token;
        Process process;

        fp = fopen("/proc/self/status", "r");
        if (fp == NULL) {
            printf("Error: could not open /proc/self/status\n");
            break;
        }

        while (fgets(line, sizeof(line), fp)!= NULL) {
            token = strtok(line, ":");
            if (token == NULL) continue;

            if (strcmp(token, "Name:") == 0) {
                strcpy(process.name, strtok(NULL, " "));
            } else if (strcmp(token, "Pid:") == 0) {
                process.pid = atoi(strtok(NULL, " "));
            } else if (strcmp(token, "VmSize:") == 0) {
                process.memory_usage = atoi(strtok(NULL, " "));
                add_process(&process);
            }
        }

        fclose(fp);

        sleep(5);
    }

    free(processes);
    return 0;
}