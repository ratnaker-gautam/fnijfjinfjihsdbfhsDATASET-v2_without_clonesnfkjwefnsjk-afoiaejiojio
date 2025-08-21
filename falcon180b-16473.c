//Falcon-180B DATASET v1.0 Category: System administration ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define BUFFER_SIZE 1024

int main() {

    pid_t child_pid;
    int fd[2];
    char buffer[BUFFER_SIZE];

    // Create pipe
    if (pipe(fd) == -1) {
        perror("pipe");
        exit(1);
    }

    // Fork process
    child_pid = fork();

    if (child_pid == -1) {
        perror("fork");
        exit(1);
    } else if (child_pid == 0) {
        // Child process
        close(fd[0]);
        dup2(fd[1], STDOUT_FILENO);
        close(fd[1]);
        execlp("ls", "ls", "-l", NULL);
        perror("execlp");
        exit(1);
    } else {
        // Parent process
        close(fd[1]);
        while (read(fd[0], buffer, BUFFER_SIZE) > 0) {
            write(STDOUT_FILENO, buffer, strlen(buffer));
        }
        close(fd[0]);
        wait(NULL);
    }

    return 0;
}