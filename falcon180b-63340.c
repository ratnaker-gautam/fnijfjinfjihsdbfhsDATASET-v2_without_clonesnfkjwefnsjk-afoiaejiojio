//Falcon-180B DATASET v1.0 Category: System administration ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGS 10

int main() {
    int i, j, pid, status, num_args;
    char command[MAX_COMMAND_LENGTH];
    char *args[MAX_ARGS];

    // Prompt the user for a command
    printf("Enter a command: ");
    fgets(command, MAX_COMMAND_LENGTH, stdin);

    // Remove the newline character from the input
    command[strcspn(command, "\n")] = '\0';

    // Split the command into arguments
    num_args = 0;
    args[num_args++] = strtok(command, " ");
    while (args[num_args - 1]!= NULL && num_args < MAX_ARGS) {
        args[num_args++] = strtok(NULL, " ");
    }

    // Fork a child process to execute the command
    pid = fork();
    if (pid == 0) {
        // Child process
        execvp(args[0], args);
        perror("execvp");
        exit(1);
    } else if (pid < 0) {
        // Fork failed
        perror("fork");
        exit(1);
    }

    // Parent process waits for the child process to exit
    waitpid(pid, &status, 0);

    // Print the exit status of the child process
    printf("Child process exited with status %d\n", WEXITSTATUS(status));

    return 0;
}