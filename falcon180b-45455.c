//Falcon-180B DATASET v1.0 Category: System administration ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>
#include <signal.h>

#define BUF_SIZE 1024

void sighandler(int signo) {
    if (signo == SIGCHLD) {
        while (waitpid(-1, NULL, WNOHANG) > 0) {
            // Do nothing
        }
    }
}

int main() {
    signal(SIGCHLD, sighandler);

    pid_t pid;
    int fd[2];

    if (pipe(fd) == -1) {
        perror("pipe");
        return 1;
    }

    switch (pid = fork()) {
        case -1:
            perror("fork");
            return 1;
        case 0:
            // Child process
            close(fd[0]);
            dup2(fd[1], STDOUT_FILENO);
            close(fd[1]);

            execlp("ls", "ls", "-l", NULL);

            perror("execlp");
            return 1;
        default:
            // Parent process
            close(fd[1]);
            fd[0] = open("output.txt", O_CREAT | O_WRONLY | O_TRUNC, 0644);

            if (fd[0] == -1) {
                perror("open");
                return 1;
            }

            char buf[BUF_SIZE];

            while (read(fd[0], buf, BUF_SIZE) > 0) {
                write(STDOUT_FILENO, buf, strlen(buf));
            }

            close(fd[0]);
            waitpid(pid, NULL, 0);
            return 0;
    }
}