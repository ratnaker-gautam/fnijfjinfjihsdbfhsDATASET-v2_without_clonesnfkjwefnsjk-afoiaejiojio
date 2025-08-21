//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/wait.h>

// Define the pipe ends
#define READ_END 0
#define WRITE_END 1

int main() {
    // Create a pipe
    int fd[2];
    if (pipe(fd) == -1) {
        perror("pipe");
        exit(EXIT_FAILURE);
    }

    // Fork a child process
    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    // Child process
    if (pid == 0) {
        // Close the read end of the pipe
        close(fd[READ_END]);

        // Write a message to the pipe
        const char *msg = "Hello from the child process!";
        write(fd[WRITE_END], msg, strlen(msg));

        // Close the write end of the pipe
        close(fd[WRITE_END]);

        exit(EXIT_SUCCESS);
    }

    // Parent process
    else {
        // Close the write end of the pipe
        close(fd[WRITE_END]);

        // Read the message from the pipe
        char buf[1024];
        read(fd[READ_END], buf, sizeof(buf));

        // Print the message
        printf("Message from the child process: %s\n", buf);

        // Close the read end of the pipe
        close(fd[READ_END]);

        // Wait for the child process to terminate
        wait(NULL);

        exit(EXIT_SUCCESS);
    }

    return 0;
}