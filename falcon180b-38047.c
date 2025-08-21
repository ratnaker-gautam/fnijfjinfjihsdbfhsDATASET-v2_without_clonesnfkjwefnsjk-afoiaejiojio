//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 1024

typedef struct process {
    pid_t pid;
    char command[MAX_COMMAND_LENGTH];
    int status;
} Process;

int num_processes = 0;
Process processes[MAX_PROCESSES];

void add_process(pid_t pid, char *command) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached.\n");
        return;
    }

    processes[num_processes].pid = pid;
    strncpy(processes[num_processes].command, command, MAX_COMMAND_LENGTH);
    processes[num_processes].status = 0;

    num_processes++;
}

void remove_process(pid_t pid) {
    int i;

    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            processes[i].status = 1;
            break;
        }
    }
}

void print_processes() {
    int i;

    for (i = 0; i < num_processes; i++) {
        if (processes[i].status == 0) {
            printf("%d: %s\n", processes[i].pid, processes[i].command);
        }
    }
}

int main() {
    char input[MAX_COMMAND_LENGTH];

    while (1) {
        printf("Enter a command: ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        char *token = strtok(input, " ");
        if (token == NULL) {
            continue;
        }

        if (strcmp(token, "add") == 0) {
            token = strtok(NULL, " ");
            if (token == NULL) {
                printf("Error: Process ID required for add command.\n");
                continue;
            }

            add_process(atoi(token), input);
        } else if (strcmp(token, "remove") == 0) {
            token = strtok(NULL, " ");
            if (token == NULL) {
                printf("Error: Process ID required for remove command.\n");
                continue;
            }

            remove_process(atoi(token));
        } else if (strcmp(token, "list") == 0) {
            print_processes();
        }
    }

    return 0;
}