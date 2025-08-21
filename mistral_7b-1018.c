//MISTRAL-7B DATASET v1.0 Category: Interprocess communication ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <string.h>
#include <errno.h>

#define PIPE_NAME_LENGTH 32

int main() {
    pid_t pid;
    int fd[2];
    char pipe_name[PIPE_NAME_LENGTH];
    char message[100];

    if (pipe(fd) < 0) {
        perror("Pipe failed");
        exit(EXIT_FAILURE);
    }

    snprintf(pipe_name, PIPE_NAME_LENGTH, "pipe%d", getpid());
    mkfifo(pipe_name, 0666);

    if ((pid = fork()) < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    } else if (pid > 0) {
        close(fd[0]); // Close reading end in parent
        printf("Parent process: Writing to pipe %s\n", pipe_name);
        strcpy(message, "Hello from parent process!");
        write(fd[1], message, strlen(message) + 1);
        close(fd[1]);
        printf("Parent process: Closed writing end\n");
        wait(NULL);
        remove(pipe_name);
    } else {
        close(fd[1]); // Close writing end in child
        printf("Child process: Reading from pipe %s\n", pipe_name);
        read(fd[0], message, sizeof(message));
        printf("Child process: Received message: %s\n", message);
        close(fd[0]);

        if (getppid() != getpid()) {
            printf("Child process: Forking and creating new pipe\n");
            pid_t pid2;
            if ((pid2 = fork()) < 0) {
                perror("Fork failed");
                exit(EXIT_FAILURE);
            } else if (pid2 > 0) {
                close(fd[0]);
                exit(EXIT_SUCCESS);
            } else {
                close(fd[1]);
                main();
            }
        } else {
            printf("Child process: No parent, exiting\n");
            exit(EXIT_SUCCESS);
        }
    }

    return EXIT_SUCCESS;
}