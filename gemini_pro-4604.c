//GEMINI-pro DATASET v1.0 Category: System administration ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(int argc, char *argv[]) {
    int pid, status;

    // Check if there is a command to execute
    if (argc < 2) {
        printf("Usage: %s command [arguments]\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Create a child process
    pid = fork();

    // Error handling
    if (pid < 0) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    // Child process
    else if (pid == 0) {
        // Execute the command
        execvp(argv[1], &argv[1]);

        // Error handling
        perror("execvp");
        exit(EXIT_FAILURE);
    }

    // Parent process
    else {
        // Wait for the child process to complete
        wait(&status);

        // Check if the child process exited successfully
        if (WIFEXITED(status)) {
            printf("Child process exited with status %d\n", WEXITSTATUS(status));
        }

        // Check if the child process was terminated by a signal
        else if (WIFSIGNALED(status)) {
            printf("Child process was terminated by signal %d\n", WTERMSIG(status));
        }
    }

    exit(EXIT_SUCCESS);
}