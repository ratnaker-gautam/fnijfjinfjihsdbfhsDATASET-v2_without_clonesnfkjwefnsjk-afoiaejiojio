//Falcon-180B DATASET v1.0 Category: System administration ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGS_LENGTH 1024

// Function to execute a command
void execute_command(char *command) {
    pid_t pid;
    int status;

    if ((pid = fork()) == -1) {
        printf("Error forking process\n");
        exit(1);
    } else if (pid == 0) { // Child process
        if (execvp(command, NULL) == -1) {
            printf("Error executing command %s\n", command);
            exit(1);
        }
    } else { // Parent process
        waitpid(pid, &status, 0);
    }
}

// Function to handle input and execute commands
void handle_input(char *input) {
    char *command = NULL;
    char *args[MAX_ARGS_LENGTH] = {0};
    int argc = 0;

    // Parse input into command and arguments
    command = strtok(input, " ");
    while (command!= NULL) {
        args[argc++] = command;
        command = strtok(NULL, " ");
    }

    // Execute command
    execute_command(args[0]);
}

// Main function
int main() {
    char input[MAX_COMMAND_LENGTH];

    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        // Remove newline character from input
        input[strcspn(input, "\n")] = '\0';

        // Handle input and execute command
        handle_input(input);
    }

    return 0;
}