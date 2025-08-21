//Falcon2-11B DATASET v1.0 Category: Interprocess communication ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

// Pipe definition
#define PIPE_SIZE 1024

// Function to read from pipe
void read_from_pipe(int pipefd) {
    char buf[PIPE_SIZE];
    while (read(pipefd, buf, PIPE_SIZE) > 0) {
        printf("%s", buf);
    }
    close(pipefd);
}

// Function to write to pipe
void write_to_pipe(int pipefd, const char* message) {
    write(pipefd, message, strlen(message));
    close(pipefd);
}

int main(int argc, char* argv[]) {
    int child_pid, parent_pid;
    int pipefd[2];
    char buffer[PIPE_SIZE];

    // Create a pipe
    if (pipe(pipefd) == -1) {
        perror("Pipe creation failed");
        exit(EXIT_FAILURE);
    }

    // Fork process
    if ((parent_pid = fork()) < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    } else if (parent_pid == 0) {
        // Child process
        close(pipefd[0]); // Close the write end of the pipe
        read_from_pipe(pipefd[1]); // Read from the pipe
        exit(EXIT_SUCCESS);
    } else {
        // Parent process
        write_to_pipe(pipefd[1], "Hello from parent!"); // Write to the pipe
        close(pipefd[1]); // Close the read end of the pipe
        wait(&child_pid); // Wait for the child process to finish
        printf("Child process exited with status: %d\n", WEXITSTATUS(child_pid));
    }

    return 0;
}