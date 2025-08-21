//LLAMA2-13B DATASET v1.0 Category: Interprocess communication ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>

#define MAX_MESSAGE_LENGTH 1024

// Structure to hold the message and the sender's PID
typedef struct {
    char message[MAX_MESSAGE_LENGTH];
    pid_t sender_pid;
} message_t;

// Function to send a message to another process
void send_message(pid_t target_pid, char *message) {
    // Create a pipe for communication
    int pipe_fd[2];
    pipe(pipe_fd);

    // Fill the message structure with the message and sender's PID
    message_t message_struct = {
        .message = message,
        .sender_pid = getpid()
    };

    // Write the message structure to the pipe
    write(pipe_fd[1], &message_struct, sizeof(message_t));

    // Close the write end of the pipe
    close(pipe_fd[1]);

    // Wait for the target process to read the message
    wait(NULL);
}

// Function to receive a message from another process
void receive_message(pid_t target_pid, char *message) {
    // Create a pipe for communication
    int pipe_fd[2];
    pipe(pipe_fd);

    // Fill the message structure with the message and sender's PID
    message_t message_struct = {
        .message = message,
        .sender_pid = target_pid
    };

    // Write the message structure to the pipe
    write(pipe_fd[0], &message_struct, sizeof(message_t));

    // Close the read end of the pipe
    close(pipe_fd[0]);

    // Wait for the message to be received
    wait(NULL);
}

int main() {
    // Spawn a child process to receive the message
    pid_t child_pid = fork();
    if (child_pid == 0) {
        // Child process receives the message
        char message[] = "Hello from child!";
        receive_message(getppid(), message);
        printf("Received message: %s\n", message);
    } else {
        // Parent process sends the message
        char message[] = "Hello from parent!";
        send_message(child_pid, message);
        printf("Sent message: %s\n", message);
    }

    return 0;
}