//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 1024
#define MAX_PROCESS_NAME_LENGTH 32

typedef struct process {
    int pid;
    char name[MAX_PROCESS_NAME_LENGTH];
    int status;
} Process;

int num_processes = 0;
Process processes[MAX_PROCESSES];

void add_process(int pid, char* name) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached.\n");
        return;
    }

    Process* process = &processes[num_processes];
    process->pid = pid;
    strncpy(process->name, name, MAX_PROCESS_NAME_LENGTH);
    process->status = 0;

    num_processes++;
}

void remove_process(int pid) {
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            memmove(&processes[i], &processes[i + 1], (num_processes - i - 1) * sizeof(Process));
            num_processes--;
            break;
        }
    }
}

void update_process_status(int pid, int status) {
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            processes[i].status = status;
            break;
        }
    }
}

void print_processes() {
    printf("PID\tName\tStatus\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%d\n", processes[i].pid, processes[i].name, processes[i].status);
    }
}

int main() {
    add_process(1, "init");
    add_process(2, "login");
    add_process(3, "shell");

    print_processes();

    remove_process(2);

    print_processes();

    update_process_status(1, 1);

    print_processes();

    return 0;
}