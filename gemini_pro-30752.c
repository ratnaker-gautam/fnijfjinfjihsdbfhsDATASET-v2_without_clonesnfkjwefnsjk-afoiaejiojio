//GEMINI-pro DATASET v1.0 Category: System administration ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/resource.h>

int main() {
    // Get the current process's resource limits.
    struct rlimit rlim;
    if (getrlimit(RLIMIT_CPU, &rlim) == -1) {
        perror("getrlimit");
        return EXIT_FAILURE;
    }

    // Print the current CPU time limit.
    printf("Current CPU time limit: %ld seconds\n", rlim.rlim_max);

    // Set a new CPU time limit.
    rlim.rlim_max = 10; // Set the limit to 10 seconds.
    if (setrlimit(RLIMIT_CPU, &rlim) == -1) {
        perror("setrlimit");
        return EXIT_FAILURE;
    }

    // Create a child process.
    pid_t child_pid = fork();
    if (child_pid == -1) {
        perror("fork");
        return EXIT_FAILURE;
    }

    // In the child process, run a loop that will exceed the CPU time limit.
    if (child_pid == 0) {
        while (1) {
            // Do something that uses CPU time.
        }
    }

    // In the parent process, wait for the child process to exit.
    int status;
    if (waitpid(child_pid, &status, 0) == -1) {
        perror("waitpid");
        return EXIT_FAILURE;
    }

    // Check the exit status of the child process.
    if (WIFEXITED(status)) {
        printf("Child process exited with status %d\n", WEXITSTATUS(status));
    } else if (WIFSIGNALED(status)) {
        printf("Child process was killed by signal %d\n", WTERMSIG(status));
    }

    return EXIT_SUCCESS;
}