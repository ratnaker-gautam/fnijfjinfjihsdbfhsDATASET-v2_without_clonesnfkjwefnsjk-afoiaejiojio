//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_LINE 1024

int main(int argc, char *argv[]) {
    // Check if the user provided a command.
    if (argc < 2) {
        printf("Usage: %s <command>\n", argv[0]);
        return -1;
    }

    // Get the command from the user.
    char *command = argv[1];

    // Fork a new process.
    pid_t pid = fork();

    // Check if the fork was successful.
    if (pid < 0) {
        perror("fork");
        return -1;
    }

    // If the fork was successful, the child process will execute the command.
    if (pid == 0) {
        // Execute the command.
        execlp(command, command, NULL);

        // If the execlp() function fails, the child process will print an error message and exit.
        perror("execlp");
        exit(-1);
    }

    // If the fork was successful, the parent process will wait for the child process to finish executing.
    int status;
    waitpid(pid, &status, 0);

    // Check if the child process exited successfully.
    if (WIFEXITED(status)) {
        // Get the exit status of the child process.
        int exit_status = WEXITSTATUS(status);

        // Print the exit status of the child process.
        printf("The child process exited with status %d.\n", exit_status);
    } else {
        // The child process did not exit successfully.
        printf("The child process did not exit successfully.\n");
    }

    return 0;
}