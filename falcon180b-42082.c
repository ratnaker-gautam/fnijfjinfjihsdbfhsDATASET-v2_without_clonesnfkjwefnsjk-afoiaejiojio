//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int fd[2];
    pid_t child_pid;

    // Create a pipe for interprocess communication
    if (pipe(fd) == -1) {
        fprintf(stderr, "Error creating pipe.\n");
        exit(EXIT_FAILURE);
    }

    child_pid = fork();

    if (child_pid == -1) {
        fprintf(stderr, "Error forking.\n");
        exit(EXIT_FAILURE);
    } else if (child_pid == 0) {
        // Child process
        close(fd[0]);
        dup2(fd[1], STDOUT_FILENO);
        close(fd[1]);

        execlp("ls", "ls", "-l", NULL);

        // If the execlp() function returns, an error occurred
        fprintf(stderr, "Error executing command.\n");
        exit(EXIT_FAILURE);
    } else {
        // Parent process
        close(fd[1]);
        char buffer[BUFFER_SIZE];
        ssize_t bytes_read;

        while ((bytes_read = read(fd[0], buffer, BUFFER_SIZE)) > 0) {
            write(STDOUT_FILENO, buffer, bytes_read);
        }

        if (bytes_read == -1) {
            fprintf(stderr, "Error reading from pipe.\n");
            exit(EXIT_FAILURE);
        }

        wait(NULL);
    }

    return 0;
}