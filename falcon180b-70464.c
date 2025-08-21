//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>

#define MAX_SIZE 1024

int main() {
    int fd[2];
    char buffer[MAX_SIZE];
    pid_t child_pid;

    // create pipe
    if (pipe(fd) == -1) {
        fprintf(stderr, "Pipe failed");
        exit(1);
    }

    child_pid = fork();

    if (child_pid == 0) {
        // Child process
        close(fd[0]);
        write(fd[1], "Hello from child process!", strlen("Hello from child process!") + 1);
        close(fd[1]);
        exit(0);
    } else if (child_pid > 0) {
        // Parent process
        close(fd[1]);
        char *message = NULL;
        ssize_t bytes_read;

        bytes_read = read(fd[0], buffer, MAX_SIZE);
        if (bytes_read <= 0) {
            fprintf(stderr, "Failed to read from pipe");
            exit(1);
        }

        buffer[bytes_read] = '\0';
        message = strdup(buffer);
        printf("Message from child process: %s\n", message);
        free(message);

        close(fd[0]);
        wait(NULL);
    } else {
        // Fork failed
        fprintf(stderr, "Fork failed");
        exit(1);
    }

    return 0;
}