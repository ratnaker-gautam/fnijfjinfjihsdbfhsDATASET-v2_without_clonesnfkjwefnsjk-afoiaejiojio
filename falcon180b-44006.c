//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>
#include <sys/wait.h>

#define BUFFER_SIZE 1024

void child_process(int fd);

int main() {
    int fd[2];
    pid_t child_pid;

    // Create a pipe
    if (pipe(fd) == -1) {
        printf("Pipe creation failed\n");
        return 1;
    }

    // Fork a child process
    child_pid = fork();

    if (child_pid == -1) {
        printf("Fork failed\n");
        return 1;
    } else if (child_pid == 0) {
        // Child process
        close(fd[0]);
        child_process(fd[1]);
        exit(0);
    } else {
        // Parent process
        close(fd[1]);
        char buffer[BUFFER_SIZE];
        while (read(fd[0], buffer, BUFFER_SIZE) > 0) {
            printf("Received message: %s\n", buffer);
        }
        close(fd[0]);
        wait(NULL);
        return 0;
    }
}

void child_process(int fd) {
    char buffer[BUFFER_SIZE];

    // Send messages to the parent process
    strcpy(buffer, "Hello from child process\n");
    write(fd, buffer, strlen(buffer));

    strcpy(buffer, "Child process is exiting\n");
    write(fd, buffer, strlen(buffer));

    close(fd);
    exit(0);
}