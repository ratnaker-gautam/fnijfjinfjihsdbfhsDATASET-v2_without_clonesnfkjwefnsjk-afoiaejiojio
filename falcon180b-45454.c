//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>

#define BUFFER_SIZE 1024

// Function to send a message to the parent process
void send_message(int fd, char* message) {
    write(fd, message, strlen(message));
}

// Function to receive a message from the parent process
char* receive_message(int fd) {
    char buffer[BUFFER_SIZE];
    char* message = NULL;
    ssize_t bytes_received = read(fd, buffer, BUFFER_SIZE);

    if (bytes_received > 0) {
        buffer[bytes_received] = '\0';
        message = strdup(buffer);
    } else {
        fprintf(stderr, "Error: Failed to receive message from parent process\n");
    }

    return message;
}

int main() {
    int fd[2];
    pid_t child_pid;

    // Create a pipe for interprocess communication
    if (pipe(fd) == -1) {
        fprintf(stderr, "Error: Failed to create pipe\n");
        return 1;
    }

    // Fork a child process
    child_pid = fork();

    if (child_pid == -1) {
        fprintf(stderr, "Error: Failed to fork child process\n");
        return 1;
    } else if (child_pid == 0) {
        // Child process
        char* message = "Hello from child process!";
        send_message(fd[1], message);
        close(fd[0]);
        close(fd[1]);
        exit(0);
    } else {
        // Parent process
        char* message = receive_message(fd[0]);
        printf("Received message from child process: %s\n", message);
        free(message);
        close(fd[0]);
        close(fd[1]);
        return 0;
    }
}