//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define MAX_COMMAND_LENGTH 80
#define MAX_ARGS 10

// Function to execute a command and wait for it to finish
void execute_command(char *command) {
    pid_t pid;
    int status;

    pid = fork();

    if (pid == -1) {
        perror("fork");
        exit(1);
    } else if (pid == 0) {
        // Child process
        if (execlp(command, command, NULL) == -1) {
            perror("execlp");
            exit(1);
        }
    } else {
        // Parent process
        waitpid(pid, &status, 0);
    }
}

// Function to get user input and execute command
void get_command(char *input) {
    char *command;
    char *args[MAX_ARGS];
    int num_args;

    // Remove leading/trailing whitespace from input
    input[strcspn(input, "\r\n")] = '\0';

    // Split input into command and arguments
    command = strtok(input, " ");
    num_args = 0;

    while (command!= NULL && num_args < MAX_ARGS) {
        args[num_args++] = command;
        command = strtok(NULL, " ");
    }

    args[num_args] = NULL;

    // Execute command
    execute_command(command);
}

int main() {
    char input[MAX_COMMAND_LENGTH];

    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        get_command(input);
    }

    return 0;
}