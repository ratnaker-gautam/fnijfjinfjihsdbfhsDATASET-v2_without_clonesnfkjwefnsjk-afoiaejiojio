//LLAMA2-13B DATASET v1.0 Category: Interprocess communication ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <sys/mman.h>

#define BUFFER_SIZE 1024

void parent_process(void) {
    int fd[2];
    char buffer[BUFFER_SIZE];

    // Create a pipe for interprocess communication
    pipe(fd);

    // Fork a child process
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork failed");
        exit(EXIT_FAILURE);
    }

    // In the parent process, write a message to the pipe
    if (pid > 0) {
        printf("Parent process writing message...\n");
        write(fd[1], "Hello from the parent process!", 13);
    }

    // In the child process, read the message from the pipe
    else {
        printf("Child process reading message...\n");
        read(fd[0], buffer, BUFFER_SIZE);
        printf("Received message: %s\n", buffer);
    }

    // Wait for the child process to finish
    wait(NULL);
}

void child_process(void) {
    int fd[2];
    char buffer[BUFFER_SIZE];

    // Create a pipe for interprocess communication
    pipe(fd);

    // Fork a parent process
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork failed");
        exit(EXIT_FAILURE);
    }

    // In the child process, read a message from the pipe
    if (pid > 0) {
        printf("Child process reading message...\n");
        read(fd[0], buffer, BUFFER_SIZE);
        printf("Received message: %s\n", buffer);
    }

    // In the parent process, write a message to the pipe
    else {
        printf("Parent process writing message...\n");
        write(fd[1], "Hello from the child process!", 13);
    }

    // Wait for the parent process to finish
    wait(NULL);
}

int main(void) {
    // Spawn a child process
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork failed");
        exit(EXIT_FAILURE);
    }

    // If the child process, execute the child_process function
    if (pid > 0) {
        child_process();
    }

    // If the parent process, execute the parent_process function
    else {
        parent_process();
    }

    return 0;
}