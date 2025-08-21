//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 1000
#define MAX_PROCESS_NAME_LENGTH 50
#define MAX_PROCESS_ID_LENGTH 20

typedef struct {
    char name[MAX_PROCESS_NAME_LENGTH];
    char id[MAX_PROCESS_ID_LENGTH];
    int pid;
    int status;
} process_t;

int num_processes = 0;
process_t processes[MAX_PROCESSES];

void add_process(char* name, char* id, int pid, int status) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: maximum number of processes reached\n");
        return;
    }

    strncpy(processes[num_processes].name, name, MAX_PROCESS_NAME_LENGTH);
    strncpy(processes[num_processes].id, id, MAX_PROCESS_ID_LENGTH);
    processes[num_processes].pid = pid;
    processes[num_processes].status = status;

    num_processes++;
}

void remove_process(int index) {
    if (index < 0 || index >= num_processes) {
        printf("Error: invalid process index\n");
        return;
    }

    num_processes--;
    for (int i = index; i < num_processes; i++) {
        processes[i] = processes[i + 1];
    }
}

void update_process_status(int index, int status) {
    if (index < 0 || index >= num_processes) {
        printf("Error: invalid process index\n");
        return;
    }

    processes[index].status = status;
}

void print_processes() {
    printf("Process ID\tProcess Name\tProcess Status\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%d\n", processes[i].pid, processes[i].name, processes[i].status);
    }
}

int main() {
    add_process("Process 1", "PID 1", 1, 1);
    add_process("Process 2", "PID 2", 2, 0);
    add_process("Process 3", "PID 3", 3, 1);

    print_processes();

    remove_process(1);

    print_processes();

    update_process_status(2, 0);

    print_processes();

    return 0;
}