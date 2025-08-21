//GEMINI-pro DATASET v1.0 Category: System administration ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/resource.h>

int main(int argc, char *argv[])
{
    // Create a child process
    pid_t child_pid = fork();

    if (child_pid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    // In the parent process
    if (child_pid > 0) {
        // Wait for the child process to complete
        int status;
        waitpid(child_pid, &status, 0);

        // Check the child process's exit status
        if (WIFEXITED(status)) {
            printf("Child process exited with status %d\n", WEXITSTATUS(status));
        } else if (WIFSIGNALED(status)) {
            printf("Child process was killed by signal %d\n", WTERMSIG(status));
        } else {
            printf("Child process exited abnormally\n");
        }
    }

    // In the child process
    else {
        // Get the current resource limits
        struct rlimit rlim;
        if (getrlimit(RLIMIT_CPU, &rlim) == -1) {
            perror("getrlimit");
            exit(EXIT_FAILURE);
        }

        // Set a new CPU time limit
        rlim.rlim_cur = 5;
        if (setrlimit(RLIMIT_CPU, &rlim) == -1) {
            perror("setrlimit");
            exit(EXIT_FAILURE);
        }

        // Run a loop that will exceed the CPU time limit
        int i = 0;
        while (i < 10000000) {
            i++;
        }

        // Exit the child process
        exit(EXIT_SUCCESS);
    }

    return EXIT_SUCCESS;
}