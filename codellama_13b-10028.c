//Code Llama-13B DATASET v1.0 Category: System process viewer ; Style: asynchronous
/*
 * C System Process Viewer Example
 *
 * Asynchronous version
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
#include <sys/types.h>

// Global variables
int pid;
int status;

// Signal handler for SIGCHLD
void sigchld_handler(int sig) {
    // Wait for the child process to terminate
    waitpid(pid, &status, 0);

    // Print the exit status of the child process
    printf("Child process exited with status: %d\n", WEXITSTATUS(status));

    // Reset the global variables
    pid = 0;
    status = 0;
}

int main() {
    // Set up the signal handler for SIGCHLD
    struct sigaction sa;
    sa.sa_handler = sigchld_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGCHLD, &sa, NULL);

    // Create a child process
    pid = fork();
    if (pid == 0) {
        // Child process
        printf("Child process started\n");
        sleep(5);
        printf("Child process finished\n");
        exit(0);
    } else {
        // Parent process
        printf("Parent process started\n");
        sleep(10);
        printf("Parent process finished\n");
    }

    return 0;
}