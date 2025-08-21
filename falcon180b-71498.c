//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 80

struct process {
    char command[MAX_COMMAND_LENGTH];
    int pid;
    int status;
};

void add_process(struct process *processes, int num_processes, char *command) {
    int i;
    for (i = 0; i < num_processes; i++) {
        if (processes[i].status == 0) {
            strncpy(processes[i].command, command, MAX_COMMAND_LENGTH);
            processes[i].pid = fork();
            if (processes[i].pid == 0) {
                execlp(command, command, NULL);
                exit(1);
            }
            processes[i].status = 1;
            return;
        }
    }
    printf("Error: Maximum number of processes reached.\n");
}

void remove_process(struct process *processes, int num_processes, int pid) {
    int i;
    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid && processes[i].status == 1) {
            processes[i].status = 0;
            waitpid(pid, NULL, 0);
            return;
        }
    }
    printf("Error: Process not found.\n");
}

void list_processes(struct process *processes, int num_processes) {
    int i;
    for (i = 0; i < num_processes; i++) {
        if (processes[i].status == 1) {
            printf("%d: %s\n", processes[i].pid, processes[i].command);
        }
    }
}

int main() {
    struct process processes[MAX_PROCESSES];
    int num_processes = 0;

    printf("Enter commands to run processes (type 'list' to view processes and 'exit' to quit):\n");

    while (1) {
        char input[MAX_COMMAND_LENGTH];
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(input, "list") == 0) {
            list_processes(processes, num_processes);
        } else if (strcmp(input, "exit") == 0) {
            break;
        } else {
            add_process(processes, MAX_PROCESSES, input);
        }
    }

    return 0;
}