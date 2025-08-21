//Falcon2-11B DATASET v1.0 Category: Interprocess communication ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>

// Function to read from the pipe
void read_from_pipe(int pipefd[2]) {
    char buffer[1024];
    while (read(pipefd[0], buffer, sizeof(buffer)) > 0) {
        printf("%s\n", buffer);
    }
}

// Function to write to the pipe
void write_to_pipe(int pipefd[2], const char* message) {
    if (write(pipefd[1], message, strlen(message)) == -1) {
        perror("Error writing to pipe");
        exit(EXIT_FAILURE);
    }
}

int main() {
    // Create a pipe for communication
    int pipefd[2];
    if (pipe(pipefd) == -1) {
        perror("Error creating pipe");
        exit(EXIT_FAILURE);
    }

    // Fork a child process
    pid_t pid = fork();
    if (pid == -1) {
        perror("Error forking process");
        exit(EXIT_FAILURE);
    }

    // Child process
    if (pid == 0) {
        // Close the write end of the pipe
        close(pipefd[1]);

        // Write some data to the pipe
        char message[] = "Hello from child process!";
        write_to_pipe(pipefd, message);
        read_from_pipe(pipefd);

        // Exit the child process
        exit(EXIT_SUCCESS);
    }

    // Parent process
    else {
        // Close the read end of the pipe
        close(pipefd[0]);

        // Read from the pipe
        read_from_pipe(pipefd);

        // Exit the parent process
        exit(EXIT_SUCCESS);
    }
}