//GEMINI-pro DATASET v1.0 Category: System administration ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(int argc, char *argv[])
{
    if (argc < 2) {
        fprintf(stderr, "Usage: %s command [args]\n", argv[0]);
        return EXIT_FAILURE;
    }

    pid_t child_pid;
    int status;

    // Fork a child process.
    child_pid = fork();
    if (child_pid < 0) {
        perror("fork");
        return EXIT_FAILURE;
    }

    // Child process.
    if (child_pid == 0) {
        // Execute the command.
        execvp(argv[1], argv + 1);

        // If execvp returns, it means that the command was not found.
        perror("execvp");
        exit(EXIT_FAILURE);
    }

    // Parent process.
    else {
        // Wait for the child process to terminate.
        waitpid(child_pid, &status, 0);

        // Check the exit status of the child process.
        if (WIFEXITED(status)) {
            printf("Child process exited with status %d\n", WEXITSTATUS(status));
        } else if (WIFSIGNALED(status)) {
            printf("Child process was terminated by signal %d\n", WTERMSIG(status));
        } else {
            printf("Child process exited with unknown status\n");
        }
    }

    return EXIT_SUCCESS;
}