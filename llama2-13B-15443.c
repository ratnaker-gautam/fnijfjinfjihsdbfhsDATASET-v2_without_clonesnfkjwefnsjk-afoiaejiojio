//LLAMA2-13B DATASET v1.0 Category: Interprocess communication ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/ipc.h>

#define MESSAGE_SIZE 1024

// Structure to store message data
struct message {
    char data[MESSAGE_SIZE];
};

// Function to send message from parent to child
void send_message(int fd, char *message) {
    char buffer[MESSAGE_SIZE];
    strcpy(buffer, message);
    write(fd, buffer, strlen(buffer));
}

// Function to receive message from child
char *receive_message(int fd) {
    char buffer[MESSAGE_SIZE];
    read(fd, buffer, MESSAGE_SIZE);
    return buffer;
}

// Function to create a pipe for inter-process communication
int create_pipe(void) {
    int fd[2];
    pipe(fd);
    return fd[0];
}

// Function to execute a child process and communicate with it using the pipe
int execute_child(int fd) {
    // Fork a child process
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork failed");
        return 1;
    }
    if (pid == 0) {
        // Child process
        close(fd);
        char *message = "Hello from child!";
        send_message(fd, message);
        exit(0);
    } else {
        // Parent process
        close(fd);
        char *message = receive_message(fd);
        printf("Received message from child: %s\n", message);
        return 0;
    }
}

int main(void) {
    int fd = create_pipe();
    execute_child(fd);
    return 0;
}