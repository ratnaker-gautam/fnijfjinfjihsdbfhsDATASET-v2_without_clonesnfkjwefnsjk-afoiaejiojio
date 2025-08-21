//Falcon-180B DATASET v1.0 Category: System administration ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int i, n;
    char *args[argc];
    pid_t pid;
    int fd[2], count = 0;
    char buffer[BUFFER_SIZE];

    if (argc < 2) {
        printf("Usage: %s command\n", argv[0]);
        return 1;
    }

    for (i = 0; i < argc; i++) {
        args[i] = argv[i];
    }

    pipe(fd);

    pid = fork();

    if (pid == -1) {
        printf("Fork failed\n");
        return 1;
    } else if (pid == 0) {
        close(fd[0]);
        dup2(fd[1], STDOUT_FILENO);
        close(fd[1]);
        execvp(args[0], args);
        perror("execvp");
        return 1;
    } else {
        close(fd[1]);
        fdopen(fd[0], "r");
        while (fgets(buffer, BUFFER_SIZE, stdin)) {
            write(fd[0], buffer, strlen(buffer));
        }
        close(fd[0]);
        waitpid(pid, NULL, 0);
    }

    return 0;
}