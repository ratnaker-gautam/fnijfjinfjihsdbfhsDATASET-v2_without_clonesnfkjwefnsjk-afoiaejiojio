//Falcon-180B DATASET v1.0 Category: System administration ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s command\n", argv[0]);
        return 1;
    }

    char *command = argv[1];
    char *args[argc - 1];
    for (int i = 1; i < argc; i++) {
        args[i - 1] = argv[i];
    }

    int fd[2];
    if (pipe(fd) == -1) {
        printf("Pipe failed\n");
        return 1;
    }

    pid_t pid = fork();
    if (pid == -1) {
        printf("Fork failed\n");
        return 1;
    } else if (pid == 0) {
        // Child process
        close(fd[0]);
        dup2(fd[1], STDOUT_FILENO);
        close(fd[1]);
        execvp(command, args);
        printf("Execvp failed\n");
        return 1;
    } else {
        // Parent process
        close(fd[1]);
        char buffer[BUFFER_SIZE];
        while (read(fd[0], buffer, BUFFER_SIZE) > 0) {
            write(STDOUT_FILENO, buffer, strlen(buffer));
        }
        close(fd[0]);
        wait(NULL);
    }

    return 0;
}