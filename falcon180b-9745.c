//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PROCESSES 50
#define MAX_COMMAND_LENGTH 1024

typedef struct process {
    pid_t pid;
    int fd[2];
    char command[MAX_COMMAND_LENGTH];
} process_t;

void launch_process(process_t *process) {
    pid_t pid = fork();

    if (pid == -1) {
        fprintf(stderr, "Error forking process\n");
        exit(1);
    } else if (pid > 0) {
        close(process->fd[0]);
        waitpid(pid, NULL, 0);
    } else {
        dup2(process->fd[0], STDIN_FILENO);
        dup2(process->fd[1], STDOUT_FILENO);
        dup2(process->fd[1], STDERR_FILENO);
        close(process->fd[0]);
        close(process->fd[1]);

        char *args[3] = {"sh", "-c", process->command};
        execvp(args[0], args);
        perror("Error executing command");
        exit(1);
    }
}

int main() {
    int i, j, max_fds;
    process_t processes[MAX_PROCESSES];

    for (i = 0; i < MAX_PROCESSES; i++) {
        processes[i].pid = -1;
        processes[i].fd[0] = -1;
        processes[i].fd[1] = -1;
        strcpy(processes[i].command, "");
    }

    while (1) {
        printf("Enter command to launch (or type 'exit' to quit):\n");
        fgets(processes[0].command, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(processes[0].command, "exit") == 0) {
            break;
        }

        for (i = 0; i < MAX_PROCESSES; i++) {
            if (processes[i].pid == -1) {
                break;
            }
        }

        if (i == MAX_PROCESSES) {
            printf("Maximum number of processes reached\n");
            continue;
        }

        if (pipe(processes[i].fd) == -1) {
            perror("Error creating pipe");
            exit(1);
        }

        launch_process(&processes[i]);
    }

    return 0;
}