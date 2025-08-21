//LLAMA2-13B DATASET v1.0 Category: Interprocess communication ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <fcntl.h>

#define MAX_MESSAGE_SIZE 1024

// Structure to hold the message and the sender's PID
typedef struct {
    char message[MAX_MESSAGE_SIZE];
    pid_t sender_pid;
} message_t;

// Function to send a message from the parent process to the child process
void send_message(int fd, const char* message, pid_t sender_pid) {
    write(fd, message, strlen(message));
    close(fd);
}

// Function to receive a message from the child process and print it
void receive_message(int fd) {
    char buffer[MAX_MESSAGE_SIZE];
    read(fd, buffer, MAX_MESSAGE_SIZE);
    printf("Received message from %d: %s\n", getpid(), buffer);
    close(fd);
}

int main() {
    // Create a pipe for communication between processes
    int pipe_fd[2];
    pipe(pipe_fd);

    // Fork a child process and pass the pipe to it
    pid_t child_pid = fork();
    if (child_pid == 0) {
        close(pipe_fd[0]);
        // Child process reads from the pipe and sends a message back
        char message[] = "Hello from the child process!";
        send_message(pipe_fd[1], message, getpid());
    } else {
        close(pipe_fd[1]);
        // Parent process waits for the child process to send a message
        receive_message(pipe_fd[0]);
    }

    // Wait for the child process to finish
    wait(NULL);

    return 0;
}