//Falcon-180B DATASET v1.0 Category: System administration ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 10
#define DELIM " "

int main() {
    char input_buffer[MAX_COMMAND_LENGTH];
    char *arguments[MAX_ARGUMENTS];
    int argument_count;
    pid_t child_pid;
    int status;

    // Prompt the user for a command
    printf("Enter a command: ");

    // Read in the user's input
    fgets(input_buffer, MAX_COMMAND_LENGTH, stdin);

    // Parse the command and arguments
    argument_count = parse_command(input_buffer, arguments);

    // Fork a new process to execute the command
    child_pid = fork();

    if (child_pid == 0) {
        // Child process: execute the command
        execvp(arguments[0], arguments);
        perror("execvp");
        exit(1);
    } else if (child_pid < 0) {
        // Fork failed
        perror("fork");
        exit(1);
    } else {
        // Parent process: wait for the child to finish
        waitpid(child_pid, &status, 0);
        printf("Command completed with status %d\n", status);
    }

    return 0;
}

// Parse a command string and return the number of arguments
int parse_command(char *command, char *arguments[]) {
    int argument_count = 0;
    char *token;

    // Split the command into arguments
    token = strtok(command, DELIM);
    while (token!= NULL) {
        arguments[argument_count++] = token;
        token = strtok(NULL, DELIM);
    }

    // Terminate the argument array
    arguments[argument_count] = NULL;

    return argument_count;
}