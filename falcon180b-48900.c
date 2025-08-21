//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 80

typedef struct process {
    int pid;
    char command[MAX_COMMAND_LENGTH];
} process_t;

void add_process(process_t *processes, int num_processes, int pid, char *command) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: too many processes\n");
        return;
    }

    strncpy(processes[num_processes].command, command, MAX_COMMAND_LENGTH);
    processes[num_processes].pid = pid;
    num_processes++;
}

void remove_process(process_t *processes, int num_processes, int pid) {
    int i;

    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            memmove(&processes[i], &processes[i+1], (num_processes - i - 1) * sizeof(process_t));
            num_processes--;
            return;
        }
    }
}

void print_processes(process_t *processes, int num_processes) {
    int i;

    for (i = 0; i < num_processes; i++) {
        printf("%d: %s\n", processes[i].pid, processes[i].command);
    }
}

int main() {
    process_t processes[MAX_PROCESSES];
    int num_processes = 0;

    while (1) {
        printf("Enter command to add process (or type 'list' to view processes):\n");
        char command[MAX_COMMAND_LENGTH];
        fgets(command, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(command, "list") == 0) {
            print_processes(processes, num_processes);
        } else {
            int pid = fork();

            if (pid == -1) {
                printf("Error: fork failed\n");
            } else if (pid == 0) {
                execlp(command, command, NULL);
            } else {
                add_process(processes, num_processes, pid, command);
            }
        }
    }

    return 0;
}