//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>
#include <sys/wait.h>

#define BUFFER_SIZE 1024

void child_process(int fd);

int main(int argc, char *argv[]) {
    int fd[2];
    pid_t pid;
    char buffer[BUFFER_SIZE];

    // Create a pipe
    if (pipe(fd) == -1) {
        printf("Error creating pipe\n");
        return 1;
    }

    pid = fork();

    if (pid == -1) {
        printf("Error forking\n");
        return 1;
    } else if (pid == 0) {
        // Child process
        close(fd[0]);
        child_process(fd[1]);
        exit(0);
    } else {
        // Parent process
        close(fd[1]);
        read(fd[0], buffer, BUFFER_SIZE);
        printf("Received message: %s\n", buffer);
        close(fd[0]);
        return 0;
    }
}

void child_process(int fd) {
    char message[BUFFER_SIZE];

    // Write message to pipe
    sprintf(message, "Hello, World!");
    write(fd, message, strlen(message));

    // Close pipe
    close(fd);
}