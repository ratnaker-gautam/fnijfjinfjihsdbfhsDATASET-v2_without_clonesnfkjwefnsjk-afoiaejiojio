//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 1024

typedef struct process {
    int pid;
    char command[MAX_COMMAND_LENGTH];
    int status;
} Process;

Process processes[MAX_PROCESSES];
int num_processes = 0;

void add_process(int pid, char* command) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Too many processes\n");
        return;
    }

    processes[num_processes].pid = pid;
    strncpy(processes[num_processes].command, command, MAX_COMMAND_LENGTH);
    processes[num_processes].status = 0;

    num_processes++;
}

void remove_process(int pid) {
    int i;

    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            processes[i] = processes[--num_processes];
            break;
        }
    }
}

void update_process_status(int pid, int status) {
    int i;

    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            processes[i].status = status;
            break;
        }
    }
}

void print_processes() {
    int i;

    printf("PID\tCommand\tStatus\n");

    for (i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%d\n", processes[i].pid, processes[i].command, processes[i].status);
    }
}

int main() {
    char input[MAX_COMMAND_LENGTH];
    char* token;

    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        token = strtok(input, " ");
        if (token == NULL) {
            continue;
        }

        if (strcmp(token, "list") == 0) {
            print_processes();
        } else if (strcmp(token, "add") == 0) {
            token = strtok(NULL, " ");
            if (token == NULL) {
                printf("Error: No command specified\n");
            } else {
                add_process(atoi(token), token);
            }
        } else if (strcmp(token, "remove") == 0) {
            token = strtok(NULL, " ");
            if (token == NULL) {
                printf("Error: No PID specified\n");
            } else {
                remove_process(atoi(token));
            }
        } else {
            printf("Error: Invalid command\n");
        }
    }

    return 0;
}