//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    // Create two pipes: one for reading and one for writing
    int pipe_fd[2];
    if (pipe(pipe_fd) == -1) {
        perror("pipe");
        exit(EXIT_FAILURE);
    }

    // Create a child process
    int pid = fork();
    if (pid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    // Send a message to the child process
    if (pid == 0) {
        // Close read end of the pipe to avoid blocking
        close(pipe_fd[0]);
        
        // Write to the pipe
        char *message = "Hello, child!";
        int ret = write(pipe_fd[1], message, strlen(message) + 1);
        if (ret < 0) {
            perror("write");
            exit(EXIT_FAILURE);
        }
        
        // Close write end of the pipe
        close(pipe_fd[1]);
        
        // Exit child process
        exit(EXIT_SUCCESS);
    } else {
        // Close write end of the pipe
        close(pipe_fd[1]);
        
        // Read from the pipe
        char buffer[1024];
        int ret = read(pipe_fd[0], buffer, sizeof(buffer));
        if (ret < 0) {
            perror("read");
            exit(EXIT_FAILURE);
        }
        
        // Print the message received from the child process
        printf("Received: %s\n", buffer);
        
        // Close read end of the pipe
        close(pipe_fd[0]);
        
        // Wait for the child process to finish
        int status;
        waitpid(pid, &status, 0);
    }

    return EXIT_SUCCESS;
}