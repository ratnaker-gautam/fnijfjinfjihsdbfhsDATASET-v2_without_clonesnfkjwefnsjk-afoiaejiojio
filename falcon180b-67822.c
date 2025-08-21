//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>

#define BUFFER_SIZE 100
#define PATH "/tmp/funny_pipe"

int main() {
    int fd[2];
    pid_t child_pid;

    // Create pipe
    if (pipe(fd) == -1) {
        printf("Pipe creation failed!\n");
        exit(1);
    }

    // Fork a child process
    child_pid = fork();

    if (child_pid == -1) {
        printf("Fork failed!\n");
        close(fd[0]);
        close(fd[1]);
        exit(1);
    } else if (child_pid == 0) {
        // Child process writes to pipe
        char message[] = "Hello, funny world!";
        write(fd[1], message, strlen(message));
        close(fd[0]);
        close(fd[1]);
        exit(0);
    } else {
        // Parent process reads from pipe
        char buffer[BUFFER_SIZE];
        int bytes_read;

        // Close reading end of pipe
        close(fd[1]);

        // Create a new file descriptor for reading from pipe
        fd[1] = open(PATH, O_RDONLY);

        while ((bytes_read = read(fd[1], buffer, BUFFER_SIZE)) > 0) {
            printf("Received message: %s\n", buffer);
        }

        close(fd[1]);
        exit(0);
    }

    return 0;
}