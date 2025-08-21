//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_NAME_LENGTH 20

typedef struct process {
    int pid;
    char name[MAX_NAME_LENGTH];
    int status;
} Process;

Process processes[MAX_PROCESSES];
int num_processes = 0;

void add_process(int pid, char* name) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Too many processes.\n");
        return;
    }

    Process* process = &processes[num_processes];
    process->pid = pid;
    strncpy(process->name, name, MAX_NAME_LENGTH);
    process->status = 0;

    num_processes++;
}

void remove_process(int pid) {
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            processes[i].status = 1;
            break;
        }
    }
}

void update_process_status() {
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].status == 1) {
            processes[i].status = 0;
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
    add_process(1, "System Idle Process");
    add_process(2, "System");
    add_process(3, "smss.exe");

    while (1) {
        print_processes();
        update_process_status();
        sleep(1);
    }

    return 0;
}