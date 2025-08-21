//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define MAX_SIZE 1000

// Struct to hold the message data
typedef struct {
    char message[MAX_SIZE];
    int message_len;
} message_t;

// Function to send a message
void send_message(int fd, char* message) {
    message_t msg;
    strncpy(msg.message, message, MAX_SIZE);
    msg.message_len = strlen(message);

    write(fd, &msg, sizeof(msg));
}

// Function to receive a message
void receive_message(int fd, char* buffer) {
    message_t msg;
    read(fd, &msg, sizeof(msg));

    strncpy(buffer, msg.message, msg.message_len);
    buffer[msg.message_len] = '\0';
}

int main() {
    int fd[2];
    pid_t child_pid;

    // Create a pipe
    if (pipe(fd) == -1) {
        printf("Error creating pipe\n");
        return 1;
    }

    // Fork a child process
    child_pid = fork();

    if (child_pid == -1) {
        printf("Error forking child process\n");
        return 1;
    } else if (child_pid == 0) {
        // Child process
        close(fd[0]); // Close reading end of pipe

        // Send a message to the parent process
        send_message(fd[1], "Hello from the child process!");

        // Close writing end of pipe
        close(fd[1]);

        return 0;
    } else {
        // Parent process
        close(fd[1]); // Close writing end of pipe

        // Receive a message from the child process
        char buffer[MAX_SIZE];
        receive_message(fd[0], buffer);

        printf("Message from child process: %s\n", buffer);

        // Close reading end of pipe
        close(fd[0]);

        return 0;
    }
}