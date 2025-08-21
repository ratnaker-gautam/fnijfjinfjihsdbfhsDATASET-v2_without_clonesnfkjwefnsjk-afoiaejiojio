//Falcon2-11B DATASET v1.0 Category: System process viewer ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/ptrace.h>

int main() {
    pid_t pid = getpid();
    if (pid < 0) {
        printf("Error getting the process ID\n");
        return -1;
    }

    int status;
    pid_t child = fork();

    if (child < 0) {
        printf("Error creating child process\n");
        return -1;
    }

    if (child == 0) {
        // Child process
        int exit_status;
        int status = ptrace(PTRACE_TRACEME, 0, 0, 0);
        if (status < 0) {
            printf("Error in PTRACE_TRACEME\n");
            return -1;
        }

        int ret = execvp("sleep", "sleep");
        if (ret < 0) {
            printf("Error executing sleep\n");
            return -1;
        }
    }

    else {
        // Parent process
        int ret = waitpid(child, &status, 0);
        if (ret < 0) {
            printf("Error waiting for child process\n");
            return -1;
        }

        // Check exit status
        if (WIFEXITED(status)) {
            printf("Child process exited with status %d\n", WEXITSTATUS(status));
        }
        else if (WIFSIGNALED(status)) {
            printf("Child process was terminated by signal %d\n", WTERMSIG(status));
        }
        else if (WIFSTOPPED(status)) {
            printf("Child process was stopped by signal %d\n", WSTOPSIG(status));
        }
        else if (WIFCONTINUED(status)) {
            printf("Child process was continued\n");
        }
        else {
            printf("Unknown status\n");
        }
    }

    return 0;
}