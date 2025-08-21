//Falcon2-11B DATASET v1.0 Category: File system simulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <signal.h>

#define MAX_FD 1024
#define MAX_PATH 1024

int main() {
    int pipe_fds[2];
    if (pipe(pipe_fds) == -1) {
        perror("pipe");
        exit(EXIT_FAILURE);
    }

    pid_t child_pid = fork();
    if (child_pid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (child_pid == 0) {
        close(pipe_fds[1]);
        dup2(pipe_fds[0], STDIN_FILENO);

        char buffer[MAX_PATH];
        int input_fd = STDIN_FILENO;
        while (1) {
            if (read(input_fd, buffer, sizeof(buffer)) == -1) {
                perror("read");
                exit(EXIT_FAILURE);
            }

            if (strcmp(buffer, "exit") == 0) {
                break;
            }

            // Process the command here
            //...

            printf("%s\n", buffer);
        }

        close(input_fd);
        exit(EXIT_SUCCESS);
    }

    close(pipe_fds[0]);

    int output_fd = STDOUT_FILENO;
    dup2(pipe_fds[1], output_fd);

    char command[MAX_PATH];
    int exit_status = 0;
    while (1) {
        if (read(STDIN_FILENO, command, sizeof(command)) == -1) {
            perror("read");
            exit(EXIT_FAILURE);
        }

        if (strcmp(command, "exit") == 0) {
            break;
        }

        // Execute the command here
        //...

        write(output_fd, command, sizeof(command));
    }

    exit(EXIT_SUCCESS);
}