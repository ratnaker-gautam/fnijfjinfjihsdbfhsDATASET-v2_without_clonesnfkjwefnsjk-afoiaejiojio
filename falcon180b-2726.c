//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LENGTH 50

typedef struct {
    pid_t pid;
    char name[MAX_PROCESS_NAME_LENGTH];
    int memory_usage;
    int cpu_usage;
} Process;

Process processes[MAX_PROCESSES];
int num_processes = 0;

void add_process(pid_t pid, const char* name) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes (%d) reached.\n", MAX_PROCESSES);
        return;
    }

    Process* process = &processes[num_processes];
    process->pid = pid;
    strncpy(process->name, name, MAX_PROCESS_NAME_LENGTH - 1);
    process->name[MAX_PROCESS_NAME_LENGTH - 1] = '\0';
    process->memory_usage = 0;
    process->cpu_usage = 0;

    num_processes++;
}

void remove_process(pid_t pid) {
    int i;
    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            num_processes--;
            break;
        }
    }
}

void update_process_memory_usage(pid_t pid, int memory_usage) {
    int i;
    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            processes[i].memory_usage = memory_usage;
            break;
        }
    }
}

void update_process_cpu_usage(pid_t pid, int cpu_usage) {
    int i;
    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            processes[i].cpu_usage = cpu_usage;
            break;
        }
    }
}

void display_processes() {
    printf("Processes:\n");
    printf("PID\tName\tMemory Usage (KB)\tCPU Usage (%)\n");

    int i;
    for (i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%d\t%d\n", processes[i].pid, processes[i].name, processes[i].memory_usage, processes[i].cpu_usage);
    }
}

int main() {
    add_process(getpid(), "Main Program");

    while (1) {
        display_processes();
        sleep(1);
    }

    return 0;
}