//GEMINI-pro DATASET v1.0 Category: System administration ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

// Define the maximum number of processes that can be spawned simultaneously
#define MAX_PROCESSES 10

// Define the maximum length of a command line
#define MAX_COMMAND_LINE_LENGTH 1024

// Declare the signal handler function
void signal_handler(int signum) {
    // Check if the signal is SIGCHLD
    if (signum == SIGCHLD) {
        // Reap any child processes that have terminated
        while (waitpid(-1, NULL, WNOHANG) > 0);
    }
}

// Declare the main function
int main(int argc, char *argv[]) {
    // Check if the number of arguments is valid
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <command>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Parse the command line
    char *command = argv[1];
    char *args[argc - 1];
    for (int i = 2; i < argc; i++) {
        args[i - 2] = argv[i];
    }

    // Set up the signal handler
    signal(SIGCHLD, signal_handler);

    // Create a pipe
    int pipefd[2];
    if (pipe(pipefd) == -1) {
        perror("pipe");
        return EXIT_FAILURE;
    }

    // Fork a child process
    pid_t child_pid = fork();
    if (child_pid == -1) {
        perror("fork");
        return EXIT_FAILURE;
    }

    // In the child process, redirect stdout to the pipe
    if (child_pid == 0) {
        close(pipefd[0]);
        dup2(pipefd[1], STDOUT_FILENO);
        close(pipefd[1]);

        // Execute the command
        execvp(command, args);

        // If execvp returns, it means that the command failed
        perror("execvp");
        exit(EXIT_FAILURE);
    }

    // In the parent process, read from the pipe and print the output
    close(pipefd[1]);
    char buffer[MAX_COMMAND_LINE_LENGTH];
    while (read(pipefd[0], buffer, sizeof(buffer)) > 0) {
        printf("%s", buffer);
    }
    close(pipefd[0]);

    // Wait for the child process to terminate
    waitpid(child_pid, NULL, 0);

    return EXIT_SUCCESS;
}