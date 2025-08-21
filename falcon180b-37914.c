//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <errno.h>

#define MAX_SIZE 1024

int main() {
    int fd1[2], fd2[2];
    char buffer1[MAX_SIZE], buffer2[MAX_SIZE];
    pid_t pid;
    int status;

    // Create a pipe
    if (pipe(fd1) == -1 || pipe(fd2) == -1) {
        printf("Pipe failed\n");
        exit(1);
    }

    // Fork a child process
    pid = fork();

    if (pid == 0) {
        // Child process
        close(fd1[0]);
        close(fd2[1]);

        dup2(fd1[1], 1);
        dup2(fd2[0], 0);

        execlp("ls", "ls", NULL);

        exit(1);
    } else if (pid < 0) {
        // Error forking
        printf("Fork Failed\n");
        exit(1);
    } else {
        // Parent process
        close(fd1[1]);
        close(fd2[0]);

        write(fd1[0], "Hello", 6);
        read(fd2[1], buffer2, MAX_SIZE);

        printf("Received: %s\n", buffer2);

        wait(&status);
    }

    return 0;
}