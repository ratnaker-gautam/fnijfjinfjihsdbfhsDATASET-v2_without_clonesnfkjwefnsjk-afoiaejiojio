//LLAMA2-13B DATASET v1.0 Category: Interprocess communication ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/mman.h>

#define BUFFER_SIZE 1024

void *create_pipe(void)
{
    int fd[2];
    if (pipe(fd) == -1) {
        perror("pipe creation failed");
        exit(EXIT_FAILURE);
    }
    return fd;
}

void write_to_pipe(int fd[2], char *message)
{
    if (write(fd[1], message, strlen(message)) == -1) {
        perror("write to pipe failed");
        exit(EXIT_FAILURE);
    }
}

char *read_from_pipe(int fd[2])
{
    char buffer[BUFFER_SIZE];
    ssize_t bytes_read;

    do {
        bytes_read = read(fd[0], buffer, BUFFER_SIZE);
        if (bytes_read == -1) {
            perror("read from pipe failed");
            exit(EXIT_FAILURE);
        }
        if (bytes_read > 0) {
            break;
        }
    } while (1);

    return buffer;
}

int main()
{
    int fd[2];
    char *message = "Hello from child process!";

    // Create pipe
    fd[0] = create_pipe();
    if (fd[0] == -1) {
        perror("pipe creation failed");
        exit(EXIT_FAILURE);
    }

    // Fork child process
    pid_t pid = fork();
    if (pid == 0) {
        // Child process
        write_to_pipe(fd, message);
        exit(EXIT_SUCCESS);
    } else if (pid > 0) {
        // Parent process
        char *buffer = read_from_pipe(fd);
        printf("Received message from child process: %s\n", buffer);
        wait(NULL);
    } else {
        perror("fork failed");
        exit(EXIT_FAILURE);
    }

    return 0;
}