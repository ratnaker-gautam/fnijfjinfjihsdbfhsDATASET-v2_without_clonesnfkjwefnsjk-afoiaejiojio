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
#define MAX_ARGUMENTS 10

int main() {
    int status;
    pid_t childpid;
    char input[MAX_COMMAND_LENGTH];
    char *command;
    char *arguments[MAX_ARGUMENTS];
    int argumentcount = 0;
    char *delimiter = " ";

    printf("Enter a command: ");
    fgets(input, MAX_COMMAND_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0';
    command = strtok(input, delimiter);

    while (command!= NULL) {
        arguments[argumentcount] = command;
        argumentcount++;
        command = strtok(NULL, delimiter);
    }

    switch (fork()) {
        case -1: // fork failed
            perror("fork");
            exit(1);
        case 0: // child process
            execvp(arguments[0], arguments);
            perror("execvp");
            exit(1);
        default: // parent process
            waitpid(childpid, &status, 0);
            if (WIFEXITED(status)) {
                printf("Child exited with status %d\n", WEXITSTATUS(status));
            } else if (WIFSIGNALED(status)) {
                printf("Child exited due to signal %d\n", WTERMSIG(status));
            } else {
                printf("Unknown exit status\n");
            }
            break;
    }

    return 0;
}