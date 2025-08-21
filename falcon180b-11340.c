//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME 20

typedef struct {
    int pid;
    char name[MAX_PROCESS_NAME];
    int memory;
} Process;

int num_processes = 0;
Process processes[MAX_PROCESSES];

void add_process(int pid, char* name, int memory) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached.\n");
        return;
    }

    Process* new_process = &processes[num_processes];
    new_process->pid = pid;
    strncpy(new_process->name, name, MAX_PROCESS_NAME);
    new_process->name[MAX_PROCESS_NAME - 1] = '\0';
    new_process->memory = memory;

    num_processes++;
}

void remove_process(int pid) {
    int i;
    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            num_processes--;
            memmove(&processes[i], &processes[i+1], sizeof(Process) * (num_processes - i));
            break;
        }
    }
}

void update_process_memory(int pid, int memory) {
    int i;
    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            processes[i].memory = memory;
            break;
        }
    }
}

void print_processes() {
    if (num_processes == 0) {
        printf("No processes running.\n");
        return;
    }

    printf("Processes running:\n");
    printf("----------------------------------------\n");
    printf("PID\tName\t\tMemory (KB)\n");
    printf("----------------------------------------\n");

    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%d\n", processes[i].pid, processes[i].name, processes[i].memory);
    }
}

int main() {
    add_process(1, "init", 10);
    add_process(2, "bash", 20);
    add_process(3, "vim", 30);

    print_processes();

    remove_process(2);

    print_processes();

    update_process_memory(1, 15);

    print_processes();

    return 0;
}