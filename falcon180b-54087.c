//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 1024

typedef struct process {
    pid_t pid;
    char command[MAX_COMMAND_LENGTH];
    int status;
} Process;

void add_process(Process *processes, int num_processes, pid_t pid) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached.\n");
        return;
    }

    for (int i = 0; i < num_processes; i++) {
        if (processes[i].pid == 0) {
            processes[i].pid = pid;
            return;
        }
    }

    printf("Error: Process not found.\n");
}

void remove_process(Process *processes, int num_processes, pid_t pid) {
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            processes[i].pid = 0;
            return;
        }
    }

    printf("Error: Process not found.\n");
}

void display_processes(Process *processes, int num_processes) {
    printf("PID\tCommand\tStatus\n");
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].pid!= 0) {
            printf("%d\t%s\t%d\n", processes[i].pid, processes[i].command, processes[i].status);
        }
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    int num_processes = 0;

    char input[MAX_COMMAND_LENGTH];
    while (1) {
        printf("Enter command to add process (or type 'list' to display processes): ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(input, "list") == 0) {
            display_processes(processes, num_processes);
        } else {
            pid_t pid = fork();

            if (pid == -1) {
                printf("Error: Fork failed.\n");
            } else if (pid == 0) {
                execlp(input, input, NULL);
                exit(EXIT_FAILURE);
            } else {
                add_process(processes, num_processes, pid);
            }
        }
    }

    return 0;
}