//Falcon2-11B DATASET v1.0 Category: Interprocess communication ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <fcntl.h>

int main() {
    // Create a pipe to connect two processes
    int pipe_read_fd[2], pipe_write_fd[2];
    if (pipe(pipe_read_fd) == -1 || pipe(pipe_write_fd) == -1) {
        perror("Error creating pipe");
        exit(EXIT_FAILURE);
    }
    
    // Fork to create two child processes
    pid_t child1, child2;
    if ((child1 = fork()) == 0) {
        // Child process 1: write to pipe
        close(pipe_read_fd[0]);
        close(pipe_write_fd[1]);
        if (dup2(pipe_write_fd[1], STDIN_FILENO) == -1) {
            perror("Error redirecting input");
            exit(EXIT_FAILURE);
        }
        if (dup2(pipe_write_fd[1], STDOUT_FILENO) == -1) {
            perror("Error redirecting output");
            exit(EXIT_FAILURE);
        }
        if (execlp("cat", "cat", "-", NULL) == -1) {
            perror("Error executing cat");
            exit(EXIT_FAILURE);
        }
    } else if ((child2 = fork()) == 0) {
        // Child process 2: read from pipe
        close(pipe_write_fd[0]);
        close(pipe_read_fd[1]);
        if (dup2(pipe_read_fd[0], STDIN_FILENO) == -1) {
            perror("Error redirecting input");
            exit(EXIT_FAILURE);
        }
        if (dup2(pipe_read_fd[0], STDOUT_FILENO) == -1) {
            perror("Error redirecting output");
            exit(EXIT_FAILURE);
        }
        if (execlp("cat", "cat", "-", NULL) == -1) {
            perror("Error executing cat");
            exit(EXIT_FAILURE);
        }
    } else {
        // Parent process: wait for children to finish
        if (waitpid(child1, NULL, 0) == -1 || waitpid(child2, NULL, 0) == -1) {
            perror("Error waiting for child processes");
            exit(EXIT_FAILURE);
        }
    }
    
    // Close pipe descriptors
    close(pipe_read_fd[0]);
    close(pipe_write_fd[1]);
    return 0;
}