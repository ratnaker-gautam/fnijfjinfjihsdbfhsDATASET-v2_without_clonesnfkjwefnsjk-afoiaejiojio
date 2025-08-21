//Falcon2-11B DATASET v1.0 Category: Interprocess communication ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

// Function to send data to the child process
void send_data(int child_fd, const char* data) {
    int bytes_written = write(child_fd, data, strlen(data));
    if (bytes_written < 0) {
        perror("Error writing to child process");
    }
}

// Function to receive data from the child process
char* receive_data(int child_fd) {
    char buffer[1024];
    int bytes_read = read(child_fd, buffer, sizeof(buffer));
    if (bytes_read < 0) {
        perror("Error reading from child process");
    }
    return strdup(buffer);
}

int main() {
    // Create a pipe for communication between parent and child processes
    int parent_fd[2];
    if (pipe(parent_fd) == -1) {
        perror("Error creating pipe");
        return 1;
    }

    // Fork a child process
    pid_t child_pid = fork();
    if (child_pid == -1) {
        perror("Error forking child process");
        return 1;
    }

    // Child process
    if (child_pid == 0) {
        // Close the read end of the pipe
        close(parent_fd[0]);

        // Open the write end of the pipe for writing
        int child_fd = parent_fd[1];
        if (fcntl(child_fd, F_DUPFD, 0) == -1) {
            perror("Error duplicating child file descriptor");
            return 1;
        }

        // Send data to the parent process
        send_data(child_fd, "Hello from the child process!\n");

        // Exit the child process
        exit(0);
    }

    // Parent process
    else {
        // Close the write end of the pipe
        close(parent_fd[1]);

        // Receive data from the child process
        char* received_data = receive_data(parent_fd[0]);
        printf("Received data: %s\n", received_data);

        // Clean up
        free(received_data);

        // Exit the parent process
        exit(0);
    }

    return 0;
}