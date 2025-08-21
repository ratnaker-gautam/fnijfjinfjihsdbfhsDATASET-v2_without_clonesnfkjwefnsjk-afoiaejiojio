//LLAMA2-13B DATASET v1.0 Category: Interprocess communication ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_MESSAGE_LENGTH 1024

// Structure to hold the message and the receiver's PID
typedef struct {
    char message[MAX_MESSAGE_LENGTH];
    pid_t receiver_pid;
} message_t;

// Function to send a message to a process
void send_message(pid_t sender_pid, pid_t receiver_pid, char *message) {
    // Create a pipe for communication
    int pipe_fd[2];
    pipe(pipe_fd);

    // Create a message structure with the message and receiver's PID
    message_t message_data = {
        .message = message,
        .receiver_pid = receiver_pid
    };

    // Write the message to the pipe
    write(pipe_fd[1], &message_data, sizeof(message_t));

    // Wait for the receiver to read the message
    wait(NULL);
}

// Function to receive a message from a process
void receive_message(pid_t receiver_pid, char *message) {
    // Create a pipe for communication
    int pipe_fd[2];
    pipe(pipe_fd);

    // Create a message structure with the receiver's PID
    message_t message_data = {
        .receiver_pid = receiver_pid
    };

    // Read the message from the pipe
    read(pipe_fd[0], &message_data, sizeof(message_t));

    // Print the received message
    printf("%s\n", message_data.message);

    // Wait for the sender to finish
    wait(NULL);
}

int main() {
    // Create two processes
    pid_t parent_pid = getpid();
    pid_t child_pid = fork();

    if (child_pid == 0) {
        // Child process
        receive_message(parent_pid, "Hello from child!");
    } else {
        // Parent process
        send_message(child_pid, parent_pid, "Hello from parent!");
    }

    return 0;
}