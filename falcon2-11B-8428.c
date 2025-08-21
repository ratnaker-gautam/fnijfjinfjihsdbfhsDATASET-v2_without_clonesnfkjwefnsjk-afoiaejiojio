//Falcon2-11B DATASET v1.0 Category: Interprocess communication ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

// Function to create a pipe and return the file descriptors
int create_pipe() {
    int pipe_fd[2];
    if (pipe(pipe_fd) == -1) {
        perror("pipe");
        exit(1);
    }
    return pipe_fd[0];
}

// Function to send a message through the pipe
void send_message(int fd, const char* message) {
    write(fd, message, strlen(message));
}

// Function to receive a message through the pipe
char* receive_message(int fd) {
    char buffer[1024];
    read(fd, buffer, sizeof(buffer));
    return strdup(buffer);
}

int main() {
    int parent_fd, child_fd;

    // Create a pipe for communication between parent and child processes
    parent_fd = create_pipe();
    if (parent_fd == -1) {
        perror("pipe");
        exit(1);
    }

    // Fork a child process
    pid_t child_pid = fork();
    if (child_pid == -1) {
        perror("fork");
        exit(1);
    }

    // In the parent process
    if (child_pid == 0) {
        // Close the read end of the pipe and exit
        close(parent_fd);
        exit(0);
    } else {
        // Close the write end of the pipe
        close(parent_fd);

        // Receive messages from the child process
        while (1) {
            char* message = receive_message(child_fd);
            printf("Received message from child: %s\n", message);

            // Send a message to the child process
            send_message(child_fd, "Message received");
        }
    }
}