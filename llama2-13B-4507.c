//LLAMA2-13B DATASET v1.0 Category: Interprocess communication ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>

#define MAX_MESSAGE_LENGTH 1024

// Structure to hold the message to be sent
struct message {
    char type;
    char data[MAX_MESSAGE_LENGTH];
};

// Function to send a message from parent to child
void send_message(int pipe_fd[2], struct message message) {
    char buffer[MAX_MESSAGE_LENGTH];
    // Serialize the message into a buffer
    memset(buffer, 0, MAX_MESSAGE_LENGTH);
    buffer[0] = message.type;
    strcpy(buffer + 1, message.data);
    // Write the buffer to the pipe
    write(pipe_fd[1], buffer, MAX_MESSAGE_LENGTH);
}

// Function to receive a message from child
struct message receive_message(int pipe_fd[2]) {
    char buffer[MAX_MESSAGE_LENGTH];
    // Read the buffer from the pipe
    read(pipe_fd[0], buffer, MAX_MESSAGE_LENGTH);
    // Deserialize the message from the buffer
    struct message message;
    message.type = buffer[0];
    strcpy(message.data, buffer + 1);
    return message;
}

int main() {
    // Create a pipe for communication between parent and child
    int pipe_fd[2];
    pipe(pipe_fd);

    // Fork the process
    pid_t child_pid = fork();
    if (child_pid == 0) {
        // Child process
        close(pipe_fd[0]);
        // Read the message from the pipe
        struct message message = receive_message(pipe_fd);
        printf("Received message: %c%s\n", message.type, message.data);
        // Do some work
        sleep(5);
        // Send a response message
        struct message response = {
            .type = 'R',
            .data = "Hello from child!"
        };
        send_message(pipe_fd, response);
        exit(0);
    } else {
        // Parent process
        close(pipe_fd[1]);
        // Send a message to the child
        struct message message = {
            .type = 'P',
            .data = "Hello from parent!"
        };
        send_message(pipe_fd, message);
        wait(NULL);
    }
    return 0;
}