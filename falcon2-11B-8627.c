//Falcon2-11B DATASET v1.0 Category: Interprocess communication ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
    int parent_pipe_fd[2], child_pipe_fd[2];
    int status;

    // create a pipe for parent and child processes
    pipe(parent_pipe_fd);
    pipe(child_pipe_fd);

    // fork a child process
    pid_t pid = fork();

    if (pid == 0) {
        // child process

        // close unused file descriptor for child process
        close(parent_pipe_fd[1]);

        // read from the pipe and print it
        char buffer[100];
        read(parent_pipe_fd[0], buffer, sizeof(buffer));
        printf("Child: %s\n", buffer);

        // exit child process
        exit(0);
    } else if (pid > 0) {
        // parent process

        // close unused file descriptor for parent process
        close(child_pipe_fd[1]);

        // read from the pipe and print it
        char buffer[100];
        read(child_pipe_fd[0], buffer, sizeof(buffer));
        printf("Parent: %s\n", buffer);

        // wait for child process to finish
        waitpid(pid, &status, 0);
    } else {
        // error in forking process
        perror("Error forking process");
        exit(1);
    }

    // close unused file descriptors
    close(parent_pipe_fd[0]);
    close(child_pipe_fd[0]);

    return 0;
}