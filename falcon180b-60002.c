//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

#define BUFFER_SIZE 1024
#define MAX_COMMANDS 10
#define READ 0
#define WRITE 1

typedef struct {
    char command[BUFFER_SIZE];
    int read_fd;
    int write_fd;
} command_t;

int main() {
    int pipe_fds[2];
    pid_t child_pid;
    int status;
    int i;
    command_t commands[MAX_COMMANDS];

    // Create pipe
    if (pipe(pipe_fds) == -1) {
        fprintf(stderr, "Pipe failed\n");
        exit(1);
    }

    // Fork child process
    child_pid = fork();

    if (child_pid == -1) {
        fprintf(stderr, "Fork failed\n");
        exit(1);
    } else if (child_pid > 0) {
        // Parent process
        close(pipe_fds[READ]);
        for (i = 0; i < MAX_COMMANDS; i++) {
            strcpy(commands[i].command, "");
        }

        while (1) {
            printf("Enter command: ");
            fgets(commands[0].command, BUFFER_SIZE, stdin);

            write(pipe_fds[WRITE], &commands[0], sizeof(command_t));

            read(pipe_fds[READ], &commands[0], sizeof(command_t));

            printf("Child sent: %s\n", commands[0].command);
        }

    } else {
        // Child process
        close(pipe_fds[WRITE]);

        while (1) {
            read(pipe_fds[READ], &commands[0], sizeof(command_t));

            if (strcmp(commands[0].command, "exit") == 0) {
                break;
            }

            system(commands[0].command);

            strcpy(commands[0].command, "");
        }

    }

    return 0;
}