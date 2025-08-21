//Falcon-180B DATASET v1.0 Category: System administration ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define BUFSIZE 1024
#define DELIM " "

int main(int argc, char *argv[]) {
    int fd[2];
    int pid;
    char *args[argc - 1];
    char input[BUFSIZE];

    if (argc < 3) {
        printf("Usage: %s command [args...]\n", argv[0]);
        return 1;
    }

    // Create a pipe
    if (pipe(fd) == -1) {
        printf("Pipe error\n");
        return 1;
    }

    // Fork a child process
    pid = fork();

    if (pid == -1) {
        printf("Fork error\n");
        return 1;
    } else if (pid == 0) {
        // Child process
        close(fd[0]);
        dup2(fd[1], STDOUT_FILENO);
        close(fd[1]);
        execlp(argv[1], argv[1], NULL);
        perror("execlp");
        return 1;
    } else {
        // Parent process
        close(fd[1]);
        read(fd[0], input, BUFSIZE);
        input[strcspn(input, DELIM)] = '\0';
        args[0] = input;
        for (int i = 1; i < argc - 1; i++) {
            args[i] = argv[i + 1];
        }
        args[argc - 1] = NULL;
        if (execvp(input, args) == -1) {
            perror("execvp");
            return 1;
        }
        wait(NULL);
    }

    return 0;
}