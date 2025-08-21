//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define MAX_PROCESSES 50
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
        fprintf(stderr, "Error: Too many processes\n");
        exit(1);
    }

    processes[num_processes].pid = fork();
    if (processes[num_processes].pid == -1) {
        fprintf(stderr, "Error: Fork failed\n");
        exit(1);
    } else if (processes[num_processes].pid == 0) {
        if (execlp(command, command, NULL) == -1) {
            fprintf(stderr, "Error: Exec failed\n");
            exit(1);
        }
    } else {
        processes[num_processes].status = 0;
        strcpy(processes[num_processes].command, command);
        num_processes++;
    }
}

void remove_process(int pid) {
    int i;
    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            waitpid(pid, &processes[i].status, WNOHANG);
            num_processes--;
            break;
        }
    }
}

int main() {
    char input[MAX_COMMAND_LENGTH];
    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';

        char* command = strtok(input, " ");
        if (command == NULL) {
            continue;
        }

        if (strcmp(command, "add") == 0) {
            char* arg = strtok(NULL, " ");
            if (arg == NULL) {
                fprintf(stderr, "Error: No command specified\n");
                continue;
            }
            add_process(arg);
        } else if (strcmp(command, "remove") == 0) {
            int pid = atoi(strtok(NULL, " "));
            remove_process(pid);
        } else if (strcmp(command, "quit") == 0) {
            break;
        } else {
            fprintf(stderr, "Error: Invalid command\n");
        }
    }

    return 0;
}