//MISTRAL-7B DATASET v1.0 Category: Interprocess communication ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>

#define PIPE_SIZE 1024

void write_pipe(int fd_write, const char *message) {
    int bytes_written = write(fd_write, message, strlen(message) + 1);
    if (bytes_written < 0) {
        perror("Error writing to pipe");
        exit(EXIT_FAILURE);
    }
}

void read_pipe(int fd_read, char *buffer, int buffer_size) {
    int bytes_read = read(fd_read, buffer, buffer_size);
    if (bytes_read < 0) {
        perror("Error reading from pipe");
        exit(EXIT_FAILURE);
    }
    buffer[bytes_read] = '\0';
}

int main() {
    int fd_pipe[2];
    char message[PIPE_SIZE] = "Hello, I'm the sender process!";
    char received_message[PIPE_SIZE];

    if (pipe(fd_pipe) < 0) {
        perror("Error creating pipe");
        exit(EXIT_FAILURE);
    }

    // Writer process
    if (fork() == 0) {
        close(fd_pipe[0]); // Close read end
        write_pipe(fd_pipe[1], message);
        close(fd_pipe[1]); // Close write end
        exit(EXIT_SUCCESS);
    }

    // Reader process
    wait(NULL); // Wait for child to finish writing

    close(fd_pipe[1]); // Close write end (already closed in child)
    read_pipe(fd_pipe[0], received_message, PIPE_SIZE);
    printf("Received message: %s\n", received_message);

    close(fd_pipe[0]);
    exit(EXIT_SUCCESS);
}