//GEMINI-pro DATASET v1.0 Category: System administration ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>

#define BUFSIZE 1024

int main(int argc, char *argv[]) {
    char *cmd = argv[1];
    char *args = argv[2];
    char buf[BUFSIZE];
    int status;

    if (!cmd) {
        fprintf(stderr, "Usage: %s <command> [<args>]\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    if (args) {
        args = strcat(args, " ");
    } else {
        args = "";
    }

    // Build the full command string
    char *full_cmd = malloc(strlen(cmd) + strlen(args) + 1);
    if (!full_cmd) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    strcpy(full_cmd, cmd);
    strcat(full_cmd, args);

    // Fork and execute the command
    pid_t child_pid = fork();
    if (child_pid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }
    if (child_pid == 0) {
        // Child process
        execlp(cmd, cmd, args, NULL);
        perror("execlp");
        exit(EXIT_FAILURE);
    }

    // Parent process
    int exit_status;
    do {
        // Wait for the child to finish
        waitpid(child_pid, &status, WNOHANG);
        sleep(1);

        // Check the status of the child
        if (WIFEXITED(status)) {
            // Child exited normally
            exit_status = WEXITSTATUS(status);
        } else if (WIFSIGNALED(status)) {
            // Child was terminated by a signal
            exit_status = WTERMSIG(status);
        } else {
            // Child is still running
            printf("Child is still running...\n");
        }
    } while (exit_status == 0);

    // Print the exit status of the child
    printf("Child exited with status %d\n", exit_status);

    // Free the allocated memory
    free(full_cmd);

    return EXIT_SUCCESS;
}