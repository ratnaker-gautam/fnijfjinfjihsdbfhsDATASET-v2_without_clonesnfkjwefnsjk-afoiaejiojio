//LLAMA2-13B DATASET v1.0 Category: Interprocess communication ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <sys/mman.h>
#include <fcntl.h>

#define PIPE_NAME "my_pipe"

void parent_process() {
    int fd[2];
    char message[] = "Hello, child!";

    // Create a pipe
    pipe(fd);

    // Write message to the pipe
    write(fd[1], message, strlen(message));

    // Fork a child process
    pid_t pid = fork();
    if (pid == 0) {
        // Child process
        close(fd[0]);
        wait(NULL);
        printf("Received message: %s\n", message);
    } else {
        // Parent process
        close(fd[1]);
        wait(NULL);
        printf("Sent message: %s\n", message);
    }
}

void child_process() {
    int fd[2];

    // Create a pipe
    pipe(fd);

    // Read message from the pipe
    char buffer[1024];
    read(fd[0], buffer, 1024);

    // Print the message
    printf("Received message: %s\n", buffer);

    // Exit the child process
    exit(0);
}

int main() {
    // Spawn the child process
    pid_t pid = fork();
    if (pid == 0) {
        child_process();
    } else {
        parent_process();
    }

    return 0;
}