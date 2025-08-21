//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>

#define MAX_MESSAGE_LENGTH 80
#define TRUE 1
#define FALSE 0

typedef struct {
    char message[MAX_MESSAGE_LENGTH];
    int length;
} Message;

int main() {
    char input[MAX_MESSAGE_LENGTH];
    int input_length;

    // Create a pipe for communication
    int pipe_fd[2];
    if (pipe(pipe_fd) == -1) {
        printf("Pipe creation failed\n");
        exit(1);
    }

    // Fork a child process
    int child_pid = fork();
    if (child_pid == -1) {
        printf("Fork failed\n");
        exit(1);
    } else if (child_pid == 0) {
        // Child process
        close(pipe_fd[0]); // Close reading end of pipe
        while (TRUE) {
            // Wait for message from parent
            Message message;
            int bytes_read = read(pipe_fd[1], &message, sizeof(Message));
            if (bytes_read <= 0) {
                printf("Error reading from pipe\n");
                exit(1);
            }
            printf("Child received message: %s\n", message.message);

            // Send response back to parent
            strcpy(message.message, "Child responded");
            message.length = strlen(message.message);
            write(pipe_fd[1], &message, sizeof(Message));
        }
    } else {
        // Parent process
        close(pipe_fd[1]); // Close writing end of pipe
        while (TRUE) {
            // Send message to child
            Message message;
            strcpy(message.message, "Parent message");
            message.length = strlen(message.message);
            write(pipe_fd[0], &message, sizeof(Message));

            // Wait for response from child
            Message response;
            int bytes_read = read(pipe_fd[0], &response, sizeof(Message));
            if (bytes_read <= 0) {
                printf("Error reading from pipe\n");
                exit(1);
            }
            printf("Parent received response: %s\n", response.message);
        }
    }

    close(pipe_fd[0]);
    close(pipe_fd[1]);
    return 0;
}