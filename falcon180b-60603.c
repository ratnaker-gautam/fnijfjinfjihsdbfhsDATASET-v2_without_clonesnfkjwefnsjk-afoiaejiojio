//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 1024

struct process {
    int pid;
    int status;
    char command[MAX_COMMAND_LENGTH];
};

int num_processes = 0;
struct process processes[MAX_PROCESSES];

void add_process(int pid, char* command) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached.\n");
        return;
    }

    processes[num_processes].pid = pid;
    strncpy(processes[num_processes].command, command, MAX_COMMAND_LENGTH);
    processes[num_processes++].status = 0;
}

void remove_process(int pid) {
    int i;

    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            processes[i].status = 1;
            break;
        }
    }
}

void wait_for_processes() {
    int i;

    for (i = 0; i < num_processes; i++) {
        if (!processes[i].status) {
            waitpid(processes[i].pid, NULL, WNOHANG);
        }
    }
}

int main() {
    char input[MAX_COMMAND_LENGTH];

    while (1) {
        printf("Enter a command to start a process or type 'exit' to quit: ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(input, "exit") == 0) {
            break;
        }

        char* token = strtok(input, " ");
        if (token == NULL) {
            printf("Error: Invalid command.\n");
            continue;
        }

        int pid = fork();

        if (pid == -1) {
            printf("Error: Fork failed.\n");
        } else if (pid == 0) {
            execlp(token, token, NULL);
            perror("execlp");
            exit(1);
        } else {
            add_process(pid, input);
        }
    }

    wait_for_processes();

    return 0;
}