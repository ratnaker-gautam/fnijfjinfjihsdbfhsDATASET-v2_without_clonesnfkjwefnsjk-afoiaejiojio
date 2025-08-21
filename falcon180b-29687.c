//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <sys/ptrace.h>
#include <sys/user.h>
#include <sys/reg.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_PROCESS_NAME_LENGTH 16

int main() {
    char command[MAX_COMMAND_LENGTH];
    int pid;

    printf("Enter a command to execute: ");
    fgets(command, MAX_COMMAND_LENGTH, stdin);

    // Remove newline character from command
    command[strcspn(command, "\n")] = '\0';

    pid = fork();

    if (pid == 0) {
        // Child process
        execlp("/bin/bash", "bash", "-c", command, NULL);
        exit(1);
    } else if (pid < 0) {
        // Error forking
        printf("Error forking\n");
        exit(1);
    } else {
        // Parent process
        int status;
        waitpid(pid, &status, 0);

        if (WIFEXITED(status)) {
            printf("Process exited with status %d\n", WEXITSTATUS(status));
        } else if (WIFSIGNALED(status)) {
            printf("Process terminated by signal %d\n", WTERMSIG(status));
        } else if (WIFSTOPPED(status)) {
            printf("Process stopped by signal %d\n", WSTOPSIG(status));
        } else {
            printf("Unknown process status\n");
        }
    }

    return 0;
}