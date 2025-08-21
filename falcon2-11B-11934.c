//Falcon2-11B DATASET v1.0 Category: System process viewer ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

int main() {
    // Get the PID of the current process
    int pid = getpid();
    printf("PID of current process: %d\n", pid);

    // Create a pipe to communicate with the child process
    int pipefd[2];
    if (pipe(pipefd) == -1) {
        perror("pipe");
        exit(1);
    }

    // Fork a child process
    int childpid = fork();
    if (childpid == -1) {
        perror("fork");
        exit(1);
    } else if (childpid == 0) {
        // Close the write end of the pipe
        close(pipefd[1]);

        // Write a message to the child process
        if (write(pipefd[0], "Hello from child process\n", strlen("Hello from child process\n")) == -1) {
            perror("write");
            exit(1);
        }

        // Read the response from the child process
        char response[1024];
        if (read(pipefd[0], response, sizeof(response)) == -1) {
            perror("read");
            exit(1);
        }

        // Print the response
        printf("Response from child process: %s\n", response);

        // Exit the child process
        exit(0);
    } else {
        // Close the read end of the pipe
        close(pipefd[0]);

        // Read the response from the child process
        char response[1024];
        if (read(pipefd[1], response, sizeof(response)) == -1) {
            perror("read");
            exit(1);
        }

        // Print the response
        printf("Response from child process: %s\n", response);

        // Wait for the child process to exit
        if (wait(NULL) == -1) {
            perror("wait");
            exit(1);
        }
    }

    // Close the pipe
    close(pipefd[1]);

    return 0;
}