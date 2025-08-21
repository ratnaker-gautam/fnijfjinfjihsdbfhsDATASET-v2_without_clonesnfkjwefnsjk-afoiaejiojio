//LLAMA2-13B DATASET v1.0 Category: Interprocess communication ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

#define BUFFER_SIZE 1024

int main() {
    int fd[2];
    char buffer[BUFFER_SIZE];
    char *message;

    // Create a pipe
    if (pipe(fd) < 0) {
        perror("Pipe creation failed");
        return 1;
    }

    // Fork a child process
    if (fork() < 0) {
        perror("Fork failed");
        return 1;
    }

    // Child process
    if (getppid() == 0) {
        // Read from the pipe
        read(fd[0], buffer, BUFFER_SIZE);
        message = buffer;

        // Print the message
        printf("Received message: %s\n", message);

        // Write a response to the pipe
        char *response = "Hello from child process!";
        write(fd[1], response, strlen(response));
    }

    // Parent process
    else {
        // Write a message to the pipe
        char *message = "Hello from parent process!";
        write(fd[1], message, strlen(message));

        // Wait for the child process to read the message
        wait(NULL);
    }

    return 0;
}