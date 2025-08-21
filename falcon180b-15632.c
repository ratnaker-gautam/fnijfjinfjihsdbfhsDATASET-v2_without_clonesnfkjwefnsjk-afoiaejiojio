//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

#define BUFFER_SIZE 100

// Struct to hold file descriptors
typedef struct {
    int read_fd;
    int write_fd;
} fd_pair;

// Function to create pipes
fd_pair create_pipes() {
    int fd[2];
    if (pipe(fd) == -1) {
        fprintf(stderr, "Pipe failed\n");
        exit(1);
    }
    fd_pair pair = {fd[0], fd[1]};
    return pair;
}

// Function to read from pipe and print to stdout
void read_from_pipe(int fd) {
    char buffer[BUFFER_SIZE];
    while (read(fd, buffer, BUFFER_SIZE) > 0) {
        printf("%s", buffer);
    }
}

// Function to write to pipe from stdin
void write_to_pipe(int fd) {
    char buffer[BUFFER_SIZE];
    while (fgets(buffer, BUFFER_SIZE, stdin)!= NULL) {
        write(fd, buffer, strlen(buffer));
    }
}

int main() {
    fd_pair pipes = create_pipes();

    // Fork child process
    pid_t pid = fork();
    if (pid == -1) {
        fprintf(stderr, "Fork failed\n");
        exit(1);
    } else if (pid > 0) {
        // Parent process
        close(pipes.read_fd);
        write_to_pipe(pipes.write_fd);
        close(pipes.write_fd);
    } else {
        // Child process
        close(pipes.write_fd);
        read_from_pipe(pipes.read_fd);
        close(pipes.read_fd);
    }

    return 0;
}