//MISTRAL-7B DATASET v1.0 Category: Interprocess communication ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

#define PIPE_SIZE 100

void error_handling(const char *message) {
    perror(message);
    exit(1);
}

int main() {
    int fd[2], fd2[2];
    pid_t pid;
    char msg1[PIPE_SIZE];
    char msg2[PIPE_SIZE];

    if (pipe(fd) < 0 || pipe(fd2) < 0) {
        error_handling("Pipe error");
    }

    pid = fork();

    if (pid < 0) { // error occurred
        error_handling("Fork error");
    } else if (pid > 0) { // parent process
        close(fd[0]);
        close(fd2[0]);

        write(fd[1], "Hello from parent!", strlen("Hello from parent!"));
        close(fd[1]);

        waitpid(pid, NULL, 0);

        close(fd[0]);
        close(fd[1]);

        read(fd2[0], msg2, PIPE_SIZE);
        printf("Child replied: %s\n", msg2);
        close(fd2[0]);
        close(fd2[1]);

    } else { // child process
        close(fd[1]);
        close(fd2[1]);

        read(fd[0], msg1, PIPE_SIZE);
        printf("Received message from parent: %s\n", msg1);
        close(fd[0]);

        read(fd2[0], msg2, PIPE_SIZE);
        printf("Received message from parent via fd2: %s\n", msg2);
        close(fd2[0]);

        write(fd2[1], "Hello from child!", strlen("Hello from child!"));
        close(fd2[1]);

        exit(0);
    }

    return 0;
}