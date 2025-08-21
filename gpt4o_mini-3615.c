//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

#define BUFFER_SIZE 100

void child_process(int read_fd, int write_fd) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    // Close unused write end of the pipe
    close(write_fd);

    printf("Child Process: Waiting for messages...\n");

    // Read messages from parent
    while ((bytes_read = read(read_fd, buffer, sizeof(buffer))) > 0) {
        buffer[bytes_read] = '\0'; // Null-terminate the string
        printf("Child Process: Received message: %s\n", buffer);

        // Processing: Convert message to uppercase
        for (int i = 0; i < bytes_read; i++) {
            buffer[i] = toupper(buffer[i]);
        }

        // Send processed message back to parent
        write(write_fd, buffer, bytes_read);
    }

    // Close read end of the pipe
    close(read_fd);
    exit(0); // Exit child process
}

void parent_process(int write_fd, int read_fd) {
    char buffer[BUFFER_SIZE];
    char response[BUFFER_SIZE];

    // Close unused read end of the pipe
    close(read_fd);

    // Send messages to child
    for (int i = 0; i < 5; i++) {
        snprintf(buffer, sizeof(buffer), "Message %d from Parent", i + 1);
        write(write_fd, buffer, strlen(buffer));

        // Wait for a response from child
        usleep(100000); // Sleep for 100 milliseconds for simulation
        read(read_fd, response, sizeof(response));
        response[strlen(response)] = '\0'; // Null-terminate the string
        printf("Parent Process: Received from child: %s\n", response);
    }

    // Close write end of the pipe
    close(write_fd);
}

int main() {
    int pipe1[2]; // Pipe for parent to child
    int pipe2[2]; // Pipe for child to parent
    pid_t pid;

    // Create pipes
    if (pipe(pipe1) == -1 || pipe(pipe2) == -1) {
        perror("Failed to create pipes");
        exit(EXIT_FAILURE);
    }

    // Fork to create a new process
    pid = fork();
    if (pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        // In child process
        close(pipe1[1]); // Close unused write end of pipe1
        close(pipe2[0]); // Close unused read end of pipe2
        child_process(pipe1[0], pipe2[1]);
    } else {
        // In parent process
        close(pipe1[0]); // Close unused read end of pipe1
        close(pipe2[1]); // Close unused write end of pipe2
        parent_process(pipe1[1], pipe2[0]);
        wait(NULL); // Wait for child process to finish
    }

    return 0;
}