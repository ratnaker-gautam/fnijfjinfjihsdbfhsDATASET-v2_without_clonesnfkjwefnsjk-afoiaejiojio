//GEMINI-pro DATASET v1.0 Category: System process viewer ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
    // Define the command to be executed
    char *command = "ps -aux";

    // Create a pipe to connect the parent and child processes
    int pipefd[2];
    if (pipe(pipefd) == -1) {
        perror("Could not create pipe");
        return EXIT_FAILURE;
    }

    // Create a child process
    pid_t pid = fork();
    if (pid == -1) {
        perror("Could not create child process");
        return EXIT_FAILURE;
    }

    // In the child process, redirect stdout to the write end of the pipe
    if (pid == 0) {
        dup2(pipefd[1], STDOUT_FILENO);
        close(pipefd[0]);

        // Execute the command
        execlp("/bin/sh", "sh", "-c", command, NULL);

        // If execlp returns, there was an error
        perror("Could not execute command");
        exit(EXIT_FAILURE);
    }
    // In the parent process, close the write end of the pipe
    else {
        close(pipefd[1]);

        // Read from the read end of the pipe and print the output
        char buffer[1024];
        while (read(pipefd[0], buffer, sizeof(buffer)) > 0) {
            printf("%s", buffer);
        }

        // Wait for the child process to finish
        waitpid(pid, NULL, 0);
    }

    return EXIT_SUCCESS;
}