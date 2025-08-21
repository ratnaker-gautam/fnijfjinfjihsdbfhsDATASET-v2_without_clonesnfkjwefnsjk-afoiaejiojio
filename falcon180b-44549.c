//Falcon-180B DATASET v1.0 Category: System administration ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 10

int main() {
    char command[MAX_COMMAND_LENGTH];
    char *arguments[MAX_ARGUMENTS];
    int num_arguments = 0;
    pid_t child_pid;

    printf("Enter command: ");
    fgets(command, MAX_COMMAND_LENGTH, stdin);

    // Parse command and arguments
    char *token = strtok(command, " ");
    while (token!= NULL) {
        arguments[num_arguments] = token;
        num_arguments++;
        if (num_arguments >= MAX_ARGUMENTS) {
            printf("Too many arguments.\n");
            exit(1);
        }
        token = strtok(NULL, " ");
    }

    child_pid = fork();

    if (child_pid == -1) {
        printf("Fork failed.\n");
        exit(1);
    } else if (child_pid == 0) {
        // Child process
        execvp(arguments[0], arguments);
        perror("execvp");
        exit(1);
    } else {
        // Parent process
        int status;
        waitpid(child_pid, &status, 0);
        if (WIFEXITED(status)) {
            printf("Child exited with status %d.\n", WEXITSTATUS(status));
        } else {
            printf("Child terminated abnormally.\n");
        }
    }

    return 0;
}