//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LENGTH 50

typedef struct {
    char name[MAX_PROCESS_NAME_LENGTH];
    int pid;
    int priority;
} process_t;

process_t processes[MAX_PROCESSES];
int num_processes = 0;

void add_process(char *name, int priority) {
    for (int i = 0; i < num_processes; i++) {
        if (strcmp(processes[i].name, name) == 0) {
            fprintf(stderr, "Process %s already exists\n", name);
            exit(1);
        }
    }

    strncpy(processes[num_processes].name, name, MAX_PROCESS_NAME_LENGTH);
    processes[num_processes].pid = 0;
    processes[num_processes].priority = priority;

    num_processes++;
}

void remove_process(char *name) {
    for (int i = 0; i < num_processes; i++) {
        if (strcmp(processes[i].name, name) == 0) {
            processes[i].pid = 0;
            break;
        }
    }
}

void set_process_priority(char *name, int priority) {
    for (int i = 0; i < num_processes; i++) {
        if (strcmp(processes[i].name, name) == 0) {
            processes[i].priority = priority;
            break;
        }
    }
}

void print_processes() {
    printf("Processes:\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%s (%d)\n", processes[i].name, processes[i].priority);
    }
}

int main() {
    add_process("boot", 10);
    add_process("kernel", 20);
    add_process("init", 30);

    print_processes();

    return 0;
}