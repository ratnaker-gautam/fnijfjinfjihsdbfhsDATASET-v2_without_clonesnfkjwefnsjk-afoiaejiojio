//LLAMA2-13B DATASET v1.0 Category: Interprocess communication ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/ipc.h>

#define MSG_SIZE 1024

void* create_pipe(void) {
    int fd[2];
    if (pipe(fd) == -1) {
        perror("pipe creation failed");
        exit(EXIT_FAILURE);
    }
    return fd;
}

void* create_message(void* pipe, const char* message) {
    size_t len = strlen(message);
    if (write(pipe, message, len) == -1) {
        perror("message send failed");
        exit(EXIT_FAILURE);
    }
    return pipe;
}

void* read_message(void* pipe) {
    char buffer[MSG_SIZE];
    size_t len = read(pipe, buffer, MSG_SIZE);
    if (len == -1) {
        perror("message read failed");
        exit(EXIT_FAILURE);
    }
    return buffer;
}

int main() {
    // Create a pipe for interprocess communication
    int pipe = create_pipe();

    // Fork a child process to read from the pipe
    pid_t child_pid = fork();
    if (child_pid == 0) {
        // Child process reads from the pipe
        void* message = read_message(pipe);
        printf("Received message: %s\n", message);
    } else {
        // Parent process writes to the pipe
        void* message = create_message(pipe, "Hello, brave world!");
        printf("Sent message: %s\n", message);
    }

    // Wait for the child process to finish
    wait(NULL);

    return 0;
}