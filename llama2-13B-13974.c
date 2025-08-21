//LLAMA2-13B DATASET v1.0 Category: Interprocess communication ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <sys/types.h>

#define BUFFER_SIZE 1024

// Structure to hold the message and the sender's PID
typedef struct {
    char message[BUFFER_SIZE];
    pid_t sender_pid;
} message_t;

// Function to send a message to the other process
void send_message(int fd, const char* message, pid_t sender_pid) {
    // Write the message to the pipe
    write(fd, message, strlen(message));

    // Send the sender's PID along with the message
    write(fd, &sender_pid, sizeof(pid_t));
}

// Function to receive a message from the other process
void receive_message(int fd) {
    // Read the message from the pipe
    char buffer[BUFFER_SIZE];
    read(fd, buffer, BUFFER_SIZE);

    // Extract the sender's PID from the message
    pid_t sender_pid;
    read(fd, &sender_pid, sizeof(pid_t));

    // Print the message and the sender's PID
    printf("Received message from PID %d: %s\n", sender_pid, buffer);
}

int main() {
    // Create a pipe for interprocess communication
    int fd[2];
    pipe(fd);

    // Fork a child process
    pid_t child_pid = fork();

    // If the child process...
    if (child_pid == 0) {
        // Close the write end of the pipe
        close(fd[1]);

        // Send a message to the parent process
        char message[] = "Hello from the child!";
        send_message(fd[0], message, getpid());

        // Exit the child process
        exit(0);
    }

    // If the parent process...
    else {
        // Close the read end of the pipe
        close(fd[0]);

        // Receive a message from the child process
        receive_message(fd[1]);

        // Wait for the child process to exit
        wait(NULL);
    }

    return 0;
}