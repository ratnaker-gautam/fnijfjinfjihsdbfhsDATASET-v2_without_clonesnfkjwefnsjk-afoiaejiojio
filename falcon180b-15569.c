//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>

#define MAX_SIZE 100

void child_process(int fd) {
    char buffer[MAX_SIZE];
    close(fd);

    while (1) {
        memset(buffer, 0, MAX_SIZE);
        printf("Child: ");
        fgets(buffer, MAX_SIZE, stdin);

        write(fd, buffer, strlen(buffer));
    }
}

void parent_process(int fd) {
    char buffer[MAX_SIZE];
    close(fd);

    while (1) {
        memset(buffer, 0, MAX_SIZE);
        read(fd, buffer, MAX_SIZE);

        printf("Parent: %s", buffer);
    }
}

int main() {
    int fd[2];
    pid_t pid;

    if (pipe(fd) == -1) {
        printf("Pipe failed\n");
        return 1;
    }

    pid = fork();

    if (pid < 0) {
        printf("Fork failed\n");
        return 1;
    } else if (pid > 0) {
        close(fd[0]);
        parent_process(fd[1]);
    } else {
        close(fd[1]);
        child_process(fd[0]);
    }

    return 0;
}