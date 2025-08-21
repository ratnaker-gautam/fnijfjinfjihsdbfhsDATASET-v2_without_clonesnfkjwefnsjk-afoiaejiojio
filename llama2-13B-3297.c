//LLAMA2-13B DATASET v1.0 Category: Interprocess communication ; Style: satisfied
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <fcntl.h>

#define MAX_MESSAGE_LENGTH 1024

// Structure to store the message to be sent
typedef struct {
    char message[MAX_MESSAGE_LENGTH];
} message_t;

// Function to send a message to the other process
void send_message(int pipe_fd, char *message) {
    write(pipe_fd, message, strlen(message));
}

// Function to receive a message from the other process
char *receive_message(int pipe_fd) {
    char buffer[MAX_MESSAGE_LENGTH];
    read(pipe_fd, buffer, MAX_MESSAGE_LENGTH);
    return buffer;
}

// Main function
int main() {
    // Create a pipe for interprocess communication
    int pipe_fd[2];
    pipe(pipe_fd);

    // Fork a new process
    pid_t pid = fork();

    // In the parent process, send a message to the child process
    if (pid > 0) {
        char message[] = "Hello from the parent process!";
        send_message(pipe_fd[1], message);
    }

    // In the child process, receive the message and print it
    else {
        char *message = receive_message(pipe_fd[0]);
        printf("Received message: %s\n", message);
    }

    // Wait for the child process to finish
    wait(NULL);

    return 0;
}