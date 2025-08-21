//Falcon2-11B DATASET v1.0 Category: Interprocess communication ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

int main() {
    // Allocate memory for a buffer
    char buffer[1024];

    // Open a pipe to communicate with another process
    int pipefd[2];
    if (pipe(pipefd) == -1) {
        perror("Failed to create pipe");
        exit(EXIT_FAILURE);
    }

    // Fork a child process
    if (fork() == 0) {
        // Write a message to the pipe
        write(pipefd[1], "Hello from child process!", strlen("Hello from child process!"));

        // Exit the child process
        exit(EXIT_SUCCESS);
    }

    // Fork a parent process
    if (fork() == 0) {
        // Read the message from the pipe
        read(pipefd[0], buffer, sizeof(buffer));

        // Print the received message
        printf("Received message from child process: %s\n", buffer);

        // Close the pipe
        close(pipefd[1]);

        // Wait for the child process to exit
        wait(NULL);

        // Exit the parent process
        exit(EXIT_SUCCESS);
    }

    // Close the pipe in the parent process
    close(pipefd[0]);

    // Read the message from the pipe
    read(pipefd[1], buffer, sizeof(buffer));

    // Print the received message
    printf("Received message from child process: %s\n", buffer);

    // Close the pipe
    close(pipefd[1]);

    // Exit the parent process
    exit(EXIT_SUCCESS);
}