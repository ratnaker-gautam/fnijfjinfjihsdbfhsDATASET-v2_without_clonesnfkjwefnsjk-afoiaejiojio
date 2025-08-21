//Code Llama-13B DATASET v1.0 Category: System administration ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
    // Declare variables
    int pid;
    int status;
    int exit_status;

    // Fork a new process
    pid = fork();

    // Check if fork failed
    if (pid < 0) {
        printf("Failed to fork\n");
        return 1;
    }

    // Child process
    if (pid == 0) {
        // Do some work
        printf("Child process running\n");
        sleep(5);
        exit(0);
    }

    // Parent process
    if (pid > 0) {
        // Wait for child process to finish
        wait(&status);

        // Check if child process failed
        if (WIFEXITED(status)) {
            exit_status = WEXITSTATUS(status);
            if (exit_status != 0) {
                printf("Child process failed with exit code %d\n", exit_status);
                return 1;
            }
        }

        // Print message
        printf("Child process finished successfully\n");
        return 0;
    }

    return 0;
}