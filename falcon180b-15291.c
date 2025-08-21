//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>

#define MAX_SIZE 1024

int main() {
    int fd[2];
    char buffer[MAX_SIZE];
    pid_t child_pid;

    // Create a pipe
    if (pipe(fd) == -1) {
        perror("pipe");
        exit(1);
    }

    child_pid = fork();

    if (child_pid == -1) {
        perror("fork");
        exit(1);
    } else if (child_pid == 0) {
        // Child process

        // Close read end of pipe
        close(fd[0]);

        // Write to pipe
        strcpy(buffer, "Hello, World!");
        write(fd[1], buffer, strlen(buffer));

        // Close write end of pipe
        close(fd[1]);

        // Exit child process
        exit(0);
    } else {
        // Parent process

        // Close write end of pipe
        close(fd[1]);

        // Read from pipe
        char c;
        int count = 0;
        while (read(fd[0], &c, 1) > 0) {
            buffer[count++] = c;
        }
        buffer[count] = '\0';

        // Close read end of pipe
        close(fd[0]);

        // Print buffer
        printf("Received message: %s\n", buffer);

        // Wait for child process to exit
        wait(NULL);
    }

    return 0;
}