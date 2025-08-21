//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 1024

typedef struct process {
    pid_t pid;
    int status;
    char command[MAX_COMMAND_LENGTH];
} Process;

Process processes[MAX_PROCESSES];
int num_processes = 0;

void add_process(char* command) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Too many processes\n");
        return;
    }

    processes[num_processes].pid = fork();

    if (processes[num_processes].pid == -1) {
        printf("Error: Fork failed\n");
        return;
    } else if (processes[num_processes].pid == 0) {
        execlp(command, command, NULL);
        exit(1);
    }

    processes[num_processes].status = 0;
    strcpy(processes[num_processes].command, command);

    num_processes++;
}

void wait_for_processes() {
    while (num_processes > 0) {
        int status;
        pid_t pid = waitpid(-1, &status, WNOHANG);

        if (pid <= 0) {
            break;
        }

        for (int i = 0; i < num_processes; i++) {
            if (processes[i].pid == pid) {
                processes[i].status = status;
                num_processes--;
                break;
            }
        }
    }
}

int main() {
    char input[MAX_COMMAND_LENGTH];

    printf("Enter command: ");
    fgets(input, MAX_COMMAND_LENGTH, stdin);

    char* command = strtok(input, " ");

    if (command == NULL) {
        printf("Error: Invalid command\n");
        return 1;
    }

    add_process(command);

    while (num_processes > 0) {
        wait_for_processes();
    }

    return 0;
}