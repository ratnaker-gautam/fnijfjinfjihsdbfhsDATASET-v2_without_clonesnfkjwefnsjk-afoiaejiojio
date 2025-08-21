//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#define BUFFER_SIZE 1024

int main() {
    int fd[2];
    char buffer[BUFFER_SIZE];

    if (pipe(fd) == -1) {
        perror("Pipe failed");
        exit(1);
    }

    pid_t child_pid = fork();

    if (child_pid == -1) {
        perror("Fork failed");
        exit(1);
    } else if (child_pid == 0) {
        // Child process
        close(fd[0]);
        write(fd[1], "Hello, world!", strlen("Hello, world!"));
        close(fd[1]);
        exit(0);
    } else {
        // Parent process
        close(fd[1]);
        char* message = NULL;
        ssize_t bytes_read = read(fd[0], buffer, BUFFER_SIZE);

        if (bytes_read == -1) {
            perror("Read failed");
            exit(1);
        } else if (bytes_read == 0) {
            printf("Child process has exited.\n");
        } else {
            message = malloc(bytes_read + 1);
            if (message == NULL) {
                perror("Malloc failed");
                exit(1);
            }
            memcpy(message, buffer, bytes_read);
            message[bytes_read] = '\0';
            printf("Message from child: %s\n", message);
            free(message);
        }
        close(fd[0]);
    }

    return 0;
}