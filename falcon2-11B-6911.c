//Falcon2-11B DATASET v1.0 Category: Interprocess communication ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <sys/wait.h>

#define MAX_BUF_SIZE 100

int main(int argc, char **argv) {
    int pipefd[2];
    char buf[MAX_BUF_SIZE];

    if (pipe(pipefd) == -1) {
        perror("pipe()");
        exit(EXIT_FAILURE);
    }

    pid_t child = fork();
    if (child == 0) {
        // Child process
        close(pipefd[0]);
        dup2(pipefd[1], STDOUT_FILENO);

        while (1) {
            read(pipefd[1], buf, MAX_BUF_SIZE);
            printf("Child received: %s\n", buf);
            if (strcmp(buf, "bye") == 0) {
                break;
            }
        }

        exit(0);
    } else if (child < 0) {
        perror("fork()");
        exit(EXIT_FAILURE);
    } else {
        // Parent process
        close(pipefd[1]);
        dup2(pipefd[0], STDIN_FILENO);

        while (1) {
            printf("Parent: ");
            fgets(buf, MAX_BUF_SIZE, stdin);
            write(pipefd[0], buf, strlen(buf));

            if (strcmp(buf, "bye") == 0) {
                break;
            }
        }

        exit(0);
    }

    return 0;
}