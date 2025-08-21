//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LENGTH 50

typedef struct process {
    char name[MAX_PROCESS_NAME_LENGTH];
    int pid;
} Process;

void add_process(Process *processes, int num_processes, const char *name, int pid) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached.\n");
        return;
    }

    strncpy(processes[num_processes].name, name, MAX_PROCESS_NAME_LENGTH);
    processes[num_processes].pid = pid;
    num_processes++;
}

void remove_process(Process *processes, int num_processes, int pid) {
    int i;

    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            memmove(&processes[i], &processes[i + 1], (num_processes - i - 1) * sizeof(Process));
            num_processes--;
            break;
        }
    }
}

void print_processes(Process *processes, int num_processes) {
    int i;

    for (i = 0; i < num_processes; i++) {
        printf("%s (%d)\n", processes[i].name, processes[i].pid);
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    int num_processes = 0;

    add_process(processes, num_processes, "System", 1);
    add_process(processes, num_processes, "Chrome", 1234);
    add_process(processes, num_processes, "Firefox", 5678);

    print_processes(processes, num_processes);

    remove_process(processes, num_processes, 1234);

    print_processes(processes, num_processes);

    return 0;
}