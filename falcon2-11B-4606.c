//Falcon2-11B DATASET v1.0 Category: Interprocess communication ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

int main() {
    // Create a pipe for communication
    int pipefd[2];
    if (pipe(pipefd) == -1) {
        perror("pipe");
        exit(EXIT_FAILURE);
    }

    // Fork a child process
    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    } else if (pid == 0) {
        // Child process

        // Close the write end of the pipe
        close(pipefd[1]);

        // Wait for a message from the parent process
        char buffer[1024];
        if (read(pipefd[0], buffer, sizeof(buffer)) == -1) {
            perror("read");
            exit(EXIT_FAILURE);
        }

        // Print the received message
        printf("Received message: %s\n", buffer);

        // Send a response back to the parent process
        write(pipefd[0], "Message received\n", sizeof("Message received\n"));

        // Close the read end of the pipe
        close(pipefd[0]);

        // Wait for the parent process to exit
        wait(NULL);
    } else {
        // Parent process

        // Close the read end of the pipe
        close(pipefd[0]);

        // Wait for a message from the child process
        char buffer[1024];
        if (read(pipefd[1], buffer, sizeof(buffer)) == -1) {
            perror("read");
            exit(EXIT_FAILURE);
        }

        // Print the received message
        printf("Received message: %s\n", buffer);

        // Send a response back to the child process
        write(pipefd[1], "Message sent\n", sizeof("Message sent\n"));

        // Close the write end of the pipe
        close(pipefd[1]);

        // Wait for the child process to exit
        wait(NULL);
    }

    // Close the pipe file descriptors
    close(pipefd[0]);
    close(pipefd[1]);

    return 0;
}