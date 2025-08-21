//LLAMA2-13B DATASET v1.0 Category: Interprocess communication ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <sys/mman.h>

#define PIPE_NAME "my_pipe"
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int fd[2];
    char buffer[BUFFER_SIZE];

    // Create a pipe
    if (pipe(fd) < 0) {
        perror("Pipe creation failed");
        return 1;
    }

    // Fork a child process
    pid_t pid = fork();
    if (pid < 0) {
        perror("Fork failed");
        return 1;
    }

    // Parent process
    if (pid == 0) {
        // Write to the pipe
        write(fd[1], "Hello, world!", 13);

        // Wait for the child process to read from the pipe
        wait(NULL);

        // Print the message received from the child process
        read(fd[0], buffer, BUFFER_SIZE);
        printf("Received message: %s\n", buffer);
    }

    // Child process
    else {
        // Read from the pipe
        read(fd[0], buffer, BUFFER_SIZE);
        printf("Received message: %s\n", buffer);

        // Write to the pipe
        write(fd[1], "Hello, world!", 13);

        // Exit the child process
        exit(0);
    }

    return 0;
}