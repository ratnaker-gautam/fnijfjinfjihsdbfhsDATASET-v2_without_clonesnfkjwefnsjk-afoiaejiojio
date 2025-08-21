//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 80

typedef struct {
    int pid;
    char command[MAX_COMMAND_LENGTH];
    int status;
} Process;

void add_process(Process *processes, int count, int pid, char *command) {
    if (count >= MAX_PROCESSES) {
        printf("ERROR: Maximum number of processes reached.\n");
        return;
    }

    strncpy(processes[count].command, command, MAX_COMMAND_LENGTH);
    processes[count].pid = pid;
    processes[count].status = 0;

    printf("Added process: PID %d, Command %s\n", pid, command);
}

void remove_process(Process *processes, int count, int pid) {
    int i;

    for (i = 0; i < count; i++) {
        if (processes[i].pid == pid) {
            processes[i].status = 1;
            printf("Removed process: PID %d, Command %s\n", pid, processes[i].command);
            return;
        }
    }

    printf("Process not found.\n");
}

void list_processes(Process *processes, int count) {
    int i;

    for (i = 0; i < count; i++) {
        if (processes[i].status == 0) {
            printf("PID %d, Command %s\n", processes[i].pid, processes[i].command);
        }
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    int count = 0;

    add_process(processes, count, 1234, "Sherlock Holmes");
    add_process(processes, count, 5678, "Dr. Watson");

    list_processes(processes, count);

    remove_process(processes, count, 1234);

    list_processes(processes, count);

    return 0;
}