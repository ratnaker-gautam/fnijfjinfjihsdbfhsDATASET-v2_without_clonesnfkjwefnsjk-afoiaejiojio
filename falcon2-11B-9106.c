//Falcon2-11B DATASET v1.0 Category: Basic Unix-like Shell ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    // Create a pipe
    int pipefd[2];
    if (pipe(pipefd) == -1) {
        perror("pipe");
        return 1;
    }

    // Fork child process
    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        return 1;
    }
    else if (pid == 0) {
        // Child process
        // Read from pipe
        char buf[1024];
        read(pipefd[0], buf, sizeof(buf));
        printf("Child: %s\n", buf);

        // Close write end of pipe
        close(pipefd[1]);

        // Wait for parent to write to pipe
        if (wait(NULL) == -1) {
            perror("wait");
            return 1;
        }

        // Close read end of pipe
        close(pipefd[0]);

        // Exit child process
        exit(0);
    }
    else {
        // Parent process
        // Write to pipe
        write(pipefd[1], "Hello, world!", 13);

        // Close read end of pipe
        close(pipefd[1]);

        // Wait for child to read from pipe
        if (wait(NULL) == -1) {
            perror("wait");
            return 1;
        }

        // Close write end of pipe
        close(pipefd[0]);

        // Exit parent process
        exit(0);
    }
}