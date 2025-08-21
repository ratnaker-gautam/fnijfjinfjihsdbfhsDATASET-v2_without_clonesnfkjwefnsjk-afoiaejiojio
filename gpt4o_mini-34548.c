//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: detailed
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <wait.h>

#define BUFFER_SIZE 100

int main() {
    int pipefd[2]; // Pipe file descriptors
    pid_t pid;
    char buffer[BUFFER_SIZE];
    
    // Create a pipe
    if (pipe(pipefd) == -1) {
        perror("pipe");
        exit(EXIT_FAILURE);
    }

    // Fork a new process
    pid = fork();
    if (pid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    // Child Process
    if (pid == 0) {
        // Close the write end of the pipe in the child
        close(pipefd[1]);

        // Read the message from the parent
        read(pipefd[0], buffer, BUFFER_SIZE);
        printf("Child received message: \"%s\"\n", buffer);

        // Acknowledge by sending a message back
        char ackMessage[] = "Acknowledgment from Child";
        write(pipefd[0], ackMessage, strlen(ackMessage) + 1); // +1 to include null terminator
        
        // Close the read end before exiting
        close(pipefd[0]);
        exit(EXIT_SUCCESS);
    } else {
        // Parent Process
        // Close the read end of the pipe in the parent
        close(pipefd[0]);

        // Prepare a message to send
        char message[] = "Hello from Parent";
        write(pipefd[1], message, strlen(message) + 1); // +1 to include null terminator

        // Wait for child to finish
        wait(NULL); 

        // Prepare buffer to receive acknowledgment
        read(pipefd[1], buffer, BUFFER_SIZE);
        printf("Parent received: \"%s\"\n", buffer);
        
        // Close the write end before exiting
        close(pipefd[1]);
        exit(EXIT_SUCCESS);
    }    
}