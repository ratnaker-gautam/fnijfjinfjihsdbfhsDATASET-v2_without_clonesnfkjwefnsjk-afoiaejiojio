//Falcon-180B DATASET v1.0 Category: System administration ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define MAX_COMMAND_LENGTH 1024

int main(int argc, char *argv[]) {
    char command[MAX_COMMAND_LENGTH];
    pid_t pid;
    int status;

    printf("Enter command: ");
    if (fgets(command, MAX_COMMAND_LENGTH, stdin) == NULL) {
        fprintf(stderr, "Error: Failed to read command.\n");
        return 1;
    }

    pid = fork();
    if (pid == -1) {
        fprintf(stderr, "Error: Failed to fork.\n");
        return 1;
    } else if (pid == 0) {
        // Child process
        char *args[3];
        args[0] = "sh";
        args[1] = "-c";
        args[2] = command;

        execvp("sh", args);
        fprintf(stderr, "Error: Failed to execute command.\n");
        return 1;
    } else {
        // Parent process
        waitpid(pid, &status, 0);
        if (WIFEXITED(status)) {
            printf("Command exited with status %d.\n", WEXITSTATUS(status));
        } else if (WIFSIGNALED(status)) {
            printf("Command was terminated by signal %d.\n", WTERMSIG(status));
        } else {
            printf("Command exited abnormally.\n");
        }
    }

    return 0;
}