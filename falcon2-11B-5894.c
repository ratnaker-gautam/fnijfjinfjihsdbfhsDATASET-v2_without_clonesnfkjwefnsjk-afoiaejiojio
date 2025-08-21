//Falcon2-11B DATASET v1.0 Category: Interprocess communication ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/mman.h>

#define BUFFER_SIZE 4096
#define PIPE_PATH "/tmp/pipes"

int main(int argc, char *argv[]) {
    // Create a pipe for interprocess communication
    int pipe_fd[2];
    if (pipe(pipe_fd) == -1) {
        perror("pipe()");
        exit(EXIT_FAILURE);
    }

    // Fork a child process
    pid_t pid = fork();
    if (pid == 0) {
        // Child process
        // Read from pipe
        char buffer[BUFFER_SIZE];
        read(pipe_fd[0], buffer, BUFFER_SIZE);
        printf("Received: %s\n", buffer);

        // Write to pipe
        write(pipe_fd[1], "Hello, parent!", 12);
        close(pipe_fd[1]);
    } else {
        // Parent process
        // Write to pipe
        char message[] = "Hello, child!";
        write(pipe_fd[0], message, strlen(message));
        close(pipe_fd[0]);

        // Read from pipe
        char buffer[BUFFER_SIZE];
        read(pipe_fd[1], buffer, BUFFER_SIZE);
        printf("Received: %s\n", buffer);

        // Close pipe
        close(pipe_fd[1]);
    }

    return 0;
}