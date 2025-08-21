//Falcon2-11B DATASET v1.0 Category: Interprocess communication ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>

#define BUFSIZE 1024

int main() {
    int parent_pipe_read[2], parent_pipe_write[2];
    int child_pipe_read[2], child_pipe_write[2];

    if (pipe(parent_pipe_read) == -1 || pipe(parent_pipe_write) == -1) {
        perror("pipe");
        exit(EXIT_FAILURE);
    }

    if (pipe(child_pipe_read) == -1 || pipe(child_pipe_write) == -1) {
        perror("pipe");
        exit(EXIT_FAILURE);
    }

    pid_t child_pid = fork();

    if (child_pid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    } else if (child_pid == 0) {
        // Child process
        close(parent_pipe_write[0]);
        close(parent_pipe_write[1]);
        close(child_pipe_write[0]);
        close(child_pipe_write[1]);

        dup2(child_pipe_read[0], STDIN_FILENO);
        dup2(child_pipe_read[1], STDOUT_FILENO);

        execlp("sleep", "sleep", "10", NULL);
    } else {
        // Parent process
        close(child_pipe_read[0]);
        close(child_pipe_read[1]);
        close(parent_pipe_read[0]);
        close(parent_pipe_read[1]);

        dup2(parent_pipe_write[0], STDOUT_FILENO);

        char input[BUFSIZE];
        while (1) {
            printf("Enter a command: ");
            fgets(input, BUFSIZE, stdin);

            write(parent_pipe_write[1], input, strlen(input));
            if (strcmp(input, "exit") == 0)
                break;
        }

        close(parent_pipe_write[1]);
        close(parent_pipe_write[0]);

        wait(NULL);
    }

    return 0;
}