//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

#define BUFFER_SIZE 100

// Function to simulate sending messages from parent to child
void send_messages(int write_fd) {
    const char *messages[] = {
        "Hello Child!",
        "How are you?",
        "This is a message.",
        "Goodbye Child!",
        NULL
    };

    for (int i = 0; messages[i] != NULL; i++) {
        // Send message to child
        write(write_fd, messages[i], strlen(messages[i]) + 1);
        printf("Parent sent: %s\n", messages[i]);
        sleep(1); // Simulating delay between messages
    }

    // Send termination message to child
    const char *end_message = "END";
    write(write_fd, end_message, strlen(end_message) + 1);
    printf("Parent sent termination signal.\n");
}

// Function to simulate receiving messages in the child process
void receive_messages(int read_fd) {
    char buffer[BUFFER_SIZE];

    while (1) {
        // Read message from the pipe
        ssize_t bytesRead = read(read_fd, buffer, BUFFER_SIZE);
        if (bytesRead > 0) {
            // Print the message received
            printf("Child received: %s\n", buffer);
            // Check for termination message
            if (strcmp(buffer, "END") == 0) {
                break;
            }
        } else {
            perror("Read error");
            break;
        }
    }
}

int main() {
    int pipe_fd[2];
    pid_t pid;

    // Create a pipe
    if (pipe(pipe_fd) == -1) {
        perror("Pipe error");
        exit(EXIT_FAILURE);
    }

    // Create a child process
    pid = fork();
    if (pid < 0) {
        perror("Fork error");
        exit(EXIT_FAILURE);
    }

    if (pid > 0) { // Parent process
        close(pipe_fd[0]); // Close unused read end
        send_messages(pipe_fd[1]); // Send messages to child
        close(pipe_fd[1]); // Close write end after sending all messages
        wait(NULL); // Wait for child to finish
    } else { // Child process
        close(pipe_fd[1]); // Close unused write end
        receive_messages(pipe_fd[0]); // Receive messages from parent
        close(pipe_fd[0]); // Close read end after receiving all messages
        printf("Child process finished.\n");
    }

    return 0;
}