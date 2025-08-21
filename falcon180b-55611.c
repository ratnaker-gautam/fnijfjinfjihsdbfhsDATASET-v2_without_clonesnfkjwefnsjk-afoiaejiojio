//Falcon-180B DATASET v1.0 Category: System administration ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_LINE_SIZE 1024

int main(int argc, char **argv) {
    pid_t childpid;
    int fd[2];
    char input[MAX_LINE_SIZE];
    char *cmd;

    if (argc < 2) {
        printf("Usage: %s command\n", argv[0]);
        return 1;
    }

    cmd = argv[1];
    if (pipe(fd) == -1) {
        printf("Pipe failed\n");
        return 1;
    }

    childpid = fork();
    if (childpid == -1) {
        printf("Fork failed\n");
        return 1;
    } else if (childpid == 0) {
        close(fd[0]);
        dup2(fd[1], STDOUT_FILENO);
        close(fd[1]);
        execlp("sh", "sh", "-c", cmd, NULL);
        return 1;
    } else {
        close(fd[1]);
        fdopen(fd[0], "r");
        while (fgets(input, MAX_LINE_SIZE, stdin)!= NULL) {
            write(fd[0], input, strlen(input));
        }
        close(fd[0]);
        waitpid(childpid, NULL, 0);
    }

    return 0;
}