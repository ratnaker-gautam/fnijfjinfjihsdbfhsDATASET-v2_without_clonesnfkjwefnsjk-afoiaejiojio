//MISTRAL-7B DATASET v1.0 Category: Interprocess communication ; Style: light-weight
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

#define PIPE_SIZE 1024

void write_to_pipe(int fd_write) {
    char msg[] = "Hello, I am the parent process!";

    if (write(fd_write, msg, strlen(msg) + 1) < 0) {
        perror("Error writing to pipe");
        exit(EXIT_FAILURE);
    }
}

void read_from_pipe(int fd_read) {
    char buffer[PIPE_SIZE];
    ssize_t n;

    while ((n = read(fd_read, buffer, PIPE_SIZE)) > 0) {
        printf("Child received: %s", buffer);
    }

    if (n == -1) {
        perror("Error reading from pipe");
        exit(EXIT_FAILURE);
    }
}

int main() {
    int fd_parent_to_child[2], fd_child_to_parent[2];
    pid_t pid;

    if (pipe(fd_parent_to_child) < 0 || pipe(fd_child_to_parent) < 0) {
        perror("Error creating pipes");
        exit(EXIT_FAILURE);
    }

    pid = fork();

    if (pid < 0) {
        perror("Error forking");
        exit(EXIT_FAILURE);
    }

    if (pid > 0) { // Parent process
        close(fd_parent_to_child[0]);
        close(fd_child_to_parent[1]);

        write_to_pipe(fd_parent_to_child[1]);
        close(fd_parent_to_child[1]);

        wait(NULL);
    } else { // Child process
        close(fd_parent_to_child[1]);
        close(fd_child_to_parent[0]);

        read_from_pipe(fd_child_to_parent[0]);
        close(fd_child_to_parent[0]);

        exit(EXIT_SUCCESS);
    }

    return EXIT_SUCCESS;
}