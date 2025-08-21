//MISTRAL-7B DATASET v1.0 Category: Interprocess communication ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <signal.h>
#include <sys/wait.h>

#define PIPE_NAME "my_pipe"
#define DATA_SIZE 100

void pipe_handler(int sig) {
    int status;
    pid_t child_pid = waitpid(-1, &status, WNOHANG);

    if (child_pid > 0) {
        printf("Parent: Child finished reading data.\n");
    }
}

int main() {
    int fd[2], i;
    char data[DATA_SIZE];
    pid_t child_pid;

    if (pipe(fd) < 0) {
        perror("Pipe failed");
        exit(1);
    }

    if ((child_pid = fork()) < 0) {
        perror("Fork failed");
        exit(1);
    }

    if (child_pid > 0) { // Parent process
        signal(SIGCHLD, pipe_handler);

        close(fd[0]); // Close reading end

        strcpy(data, "Hello, Child!");
        write(fd[1], data, strlen(data) + 1); // Write data to pipe
        close(fd[1]); // Close writing end

        printf("Parent: Data written to pipe.\n");
        waitpid(child_pid, NULL, 0); // Wait for child process to finish
        printf("Parent: Child finished.\n");
    } else { // Child process
        close(fd[1]); // Close writing end

        read(fd[0], data, DATA_SIZE); // Read data from pipe
        printf("Child: Received data: %s\n", data);
        close(fd[0]); // Close reading end

        exit(0);
    }

    return 0;
}