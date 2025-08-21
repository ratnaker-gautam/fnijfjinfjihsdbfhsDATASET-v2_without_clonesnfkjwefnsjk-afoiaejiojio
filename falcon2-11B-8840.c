//Falcon2-11B DATASET v1.0 Category: System administration ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>

int main(int argc, char *argv[]) {
    int pipefd[2];
    pid_t childpid;
    char buffer[1024];

    if (pipe(pipefd) == -1) {
        perror("pipe");
        exit(EXIT_FAILURE);
    }

    childpid = fork();
    if (childpid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (childpid == 0) {
        close(pipefd[0]);

        while (read(pipefd[1], buffer, sizeof(buffer)) > 0) {
            printf("%s", buffer);
        }

        exit(0);
    } else {
        close(pipefd[1]);

        if (dup2(pipefd[0], STDIN_FILENO) == -1) {
            perror("dup2");
            exit(EXIT_FAILURE);
        }

        if (dup2(pipefd[0], STDOUT_FILENO) == -1) {
            perror("dup2");
            exit(EXIT_FAILURE);
        }

        if (execvp("cat", &buffer[0]) == -1) {
            perror("execvp");
            exit(EXIT_FAILURE);
        }
    }

    return 0;
}