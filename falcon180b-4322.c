//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

#define BUFFER_SIZE 1024

int main() {
    int fd1[2], fd2[2];
    char buffer1[BUFFER_SIZE], buffer2[BUFFER_SIZE];
    pid_t pid;

    // Create pipes
    if (pipe(fd1) == -1 || pipe(fd2) == -1) {
        fprintf(stderr, "Pipe creation failed\n");
        exit(1);
    }

    pid = fork();

    if (pid == -1) {
        fprintf(stderr, "Fork failed\n");
        exit(1);
    } else if (pid == 0) {
        // Child process
        close(fd1[0]);
        close(fd2[1]);
        dup2(fd1[1], STDOUT_FILENO);
        dup2(fd2[0], STDIN_FILENO);
        close(fd1[1]);
        close(fd2[0]);

        execlp("cat", "cat", NULL);
        fprintf(stderr, "Execlp failed\n");
        exit(1);
    } else {
        // Parent process
        close(fd1[1]);
        close(fd2[0]);

        char *args[3] = {"echo", "Hello", NULL};
        pid_t child_pid;

        // Replace stdout with write end of pipe1
        dup2(fd1[1], STDOUT_FILENO);
        close(fd1[1]);

        // Replace stdin with read end of pipe2
        dup2(fd2[0], STDIN_FILENO);
        close(fd2[0]);

        child_pid = fork();

        if (child_pid == -1) {
            fprintf(stderr, "Fork failed\n");
            exit(1);
        } else if (child_pid == 0) {
            // Child process
            close(fd1[0]);
            close(fd2[1]);
            execvp("ls", args);
            fprintf(stderr, "Execvp failed\n");
            exit(1);
        } else {
            // Parent process
            close(fd1[1]);
            close(fd2[0]);

            char buffer[BUFFER_SIZE];
            while (fgets(buffer, BUFFER_SIZE, stdin)!= NULL) {
                write(fd1[0], buffer, strlen(buffer));
            }

            close(fd1[0]);
        }
    }

    return 0;
}