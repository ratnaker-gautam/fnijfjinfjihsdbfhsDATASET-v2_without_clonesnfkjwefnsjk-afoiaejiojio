//MISTRAL-7B DATASET v1.0 Category: Interprocess communication ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define PIPE_SIZE 1024

void write_to_pipe(int fd_write) {
    char message[] = "Hello from writer!";
    write(fd_write, message, strlen(message) + 1);
    printf("Writer: Message sent to pipe.\n");
}

void read_from_pipe(int fd_read) {
    char buffer[PIPE_SIZE];
    int bytes_read = 0;

    while ((bytes_read = read(fd_read, buffer, PIPE_SIZE)) > 0) {
        buffer[bytes_read] = '\0';
        printf("Reader: Received message: %s\n", buffer);
    }

    if (bytes_read == -1) {
        perror("Error reading from pipe");
        exit(EXIT_FAILURE);
    }
}

int main() {
    int fd_pipe[2];

    if (pipe(fd_pipe) < 0) {
        perror("Error creating pipe");
        exit(EXIT_FAILURE);
    }

    pid_t pid = fork();

    if (pid < 0) {
        perror("Error forking process");
        exit(EXIT_FAILURE);
    }

    if (pid > 0) { // Parent process
        close(fd_pipe[0]);
        write_to_pipe(fd_pipe[1]);
        close(fd_pipe[1]);
    } else { // Child process
        close(fd_pipe[1]);
        read_from_pipe(fd_pipe[0]);
        close(fd_pipe[0]);
    }

    return 0;
}