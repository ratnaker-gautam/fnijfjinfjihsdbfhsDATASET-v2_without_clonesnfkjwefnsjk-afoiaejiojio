//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_LINE_LENGTH 1024
#define MAX_COMMAND_LENGTH 4096
#define MAX_ARGUMENTS 100

// Function to split a string into an array of strings based on a delimiter
int split(char *str, char delimiter, char **output) {
    int count = 0;
    char *token;
    char *saveptr = NULL;

    token = strtok_r(str, delimiter, &saveptr);
    while (token!= NULL) {
        output[count] = token;
        count++;
        token = strtok_r(NULL, delimiter, &saveptr);
    }

    output[count] = NULL;
    return count;
}

// Function to execute a command and return its exit status
int execute_command(char **arguments) {
    pid_t pid;
    int status;

    pid = fork();
    if (pid == -1) {
        perror("fork");
        return -1;
    } else if (pid == 0) {
        execvp(arguments[0], arguments);
        perror("execvp");
        exit(1);
    } else {
        waitpid(pid, &status, 0);
        return status;
    }
}

// Function to handle a single line of input
void handle_line(char *line) {
    char *command;
    char *arguments[MAX_ARGUMENTS];
    int num_arguments;

    // Remove leading/trailing whitespace from line
    line[strcspn(line, "\n")] = '\0';

    // Split line into command and arguments
    command = strtok(line, " \t\r\n");
    num_arguments = split(command, " \t\r\n", arguments);

    // Execute command and print its output
    int status = execute_command(arguments);
    if (status == -1) {
        fprintf(stderr, "Error executing command.\n");
    } else if (WIFEXITED(status)) {
        printf("%d\n", WEXITSTATUS(status));
    } else if (WIFSIGNALED(status)) {
        printf("Killed by signal %d\n", WTERMSIG(status));
    } else {
        printf("Unknown exit status: %d\n", status);
    }
}

// Main function to read lines of input and handle them
int main(void) {
    char line[MAX_LINE_LENGTH];

    while (fgets(line, MAX_LINE_LENGTH, stdin)!= NULL) {
        handle_line(line);
    }

    return 0;
}