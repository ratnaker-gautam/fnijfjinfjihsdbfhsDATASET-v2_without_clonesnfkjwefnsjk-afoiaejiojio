//Falcon2-11B DATASET v1.0 Category: System process viewer ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>

int main(int argc, char *argv[]) {
    // Set up signal handler
    signal(SIGCHLD, SIG_IGN);

    // Get the current process ID
    pid_t pid = getpid();

    // Create a pipe to read from the child process's stdout
    int pipefd[2];
    if (pipe(pipefd) == -1) {
        perror("pipe");
        exit(1);
    }

    // Fork a child process
    pid_t child_pid = fork();
    if (child_pid == -1) {
        perror("fork");
        exit(1);
    }

    // Child process code
    if (child_pid == 0) {
        // Set the child's stdout to point to the pipe
        if (dup2(pipefd[1], STDOUT_FILENO) == -1) {
            perror("dup2");
            exit(1);
        }

        // Run the child process
        execvp(argv[1], argv + 1);

        // Handle error
        perror("execvp");
        exit(1);
    }

    // Parent process code
    char buffer[1024];
    while (read(pipefd[0], buffer, sizeof(buffer)) > 0) {
        // Print the output of the child process
        printf("%s", buffer);
    }

    // Close the pipe
    close(pipefd[0]);
    close(pipefd[1]);

    // Wait for the child process to finish
    waitpid(child_pid, NULL, 0);

    return 0;
}