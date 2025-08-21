//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>

// Define the message structure
typedef struct {
    char *message;
    int length;
} Message;

// Function to recursively send messages between processes
void communicate(int pipefd[2], Message message) {
    // Child process sends a message to the parent process
    if (fork() == 0) {
        // Write the message to the pipe
        write(pipefd[1], &message, sizeof(Message));
        // Close the write end of the pipe
        close(pipefd[1]);
        // Wait for the parent process to finish
        wait(NULL);
    } else {
        // Parent process reads a message from the pipe
        Message received_message;
        read(pipefd[0], &received_message, sizeof(Message));
        // Close the read end of the pipe
        close(pipefd[0]);
        // Recursively send the message back to the child process
        communicate(pipefd, received_message);
    }
}

int main() {
    // Create a pipe
    int pipefd[2];
    if (pipe(pipefd) == -1) {
        perror("pipe");
        exit(EXIT_FAILURE);
    }

    // Create a message
    Message message;
    message.message = "Hello, world!";
    message.length = strlen(message.message);

    // Recursively send the message between processes
    communicate(pipefd, message);

    return EXIT_SUCCESS;
}