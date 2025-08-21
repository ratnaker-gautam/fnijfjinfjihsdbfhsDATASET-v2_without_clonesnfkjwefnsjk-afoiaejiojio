//Falcon2-11B DATASET v1.0 Category: System administration ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <signal.h>

void handler(int signo) {
    printf("Received signal %d\n", signo);
}

int main(int argc, char *argv[]) {
    pid_t pid, status;
    int pipefd[2];
    char buffer[1024];

    if (pipe(pipefd) == -1) {
        perror("pipe");
        exit(1);
    }

    pid = fork();

    if (pid == 0) {
        close(pipefd[0]);

        dup2(pipefd[1], STDOUT_FILENO);

        while (1) {
            read(pipefd[1], buffer, sizeof(buffer));
            printf("Child: %s\n", buffer);
        }
    } else {
        close(pipefd[1]);

        dup2(pipefd[0], STDIN_FILENO);

        char *command = "ls -l";
        pid = fork();

        if (pid == 0) {
            execl("/bin/bash", "bash", "-c", command, NULL);
            perror("execl");
            exit(1);
        } else {
            waitpid(pid, &status, 0);
            printf("Parent: Child process finished with status %d\n", WEXITSTATUS(status));
        }

        close(pipefd[1]);

        int devnull = open("/dev/null", O_RDWR);

        if (devnull == -1) {
            perror("open");
            exit(1);
        }

        dup2(devnull, STDOUT_FILENO);
        dup2(devnull, STDERR_FILENO);

        close(devnull);

        if (kill(pid, SIGTERM) == -1) {
            perror("kill");
            exit(1);
        }

        printf("Parent: Sending SIGTERM to child\n");

        if (kill(pid, SIGKILL) == -1) {
            perror("kill");
            exit(1);
        }

        printf("Parent: Sending SIGKILL to child\n");

        close(pipefd[1]);

        close(pipefd[0]);

        printf("Parent: Child process terminated\n");
    }

    close(pipefd[1]);

    close(pipefd[0]);

    return 0;
}