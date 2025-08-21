//Falcon2-11B DATASET v1.0 Category: Interprocess communication ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define BUFSIZE 100

int create_pipe() {
    int pipefd[2];
    if (pipe(pipefd) == -1) {
        perror("Error creating pipe");
        exit(EXIT_FAILURE);
    }

    return pipefd[0];
}

int read_from_pipe(int fd) {
    char buf[BUFSIZE];
    if (read(fd, buf, BUFSIZE) == -1) {
        perror("Error reading from pipe");
        exit(EXIT_FAILURE);
    }

    printf("%s\n", buf);

    return 0;
}

int main() {
    int pipefd[2];
    if (create_pipe() == -1) {
        perror("Error creating pipe");
        exit(EXIT_FAILURE);
    }

    pid_t pid = fork();

    if (pid == -1) {
        perror("Error forking");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        read_from_pipe(pipefd[1]);
    } else {
        write(pipefd[0], "Hello, World!\n", strlen("Hello, World!\n"));

        wait(NULL);
    }

    return 0;
}