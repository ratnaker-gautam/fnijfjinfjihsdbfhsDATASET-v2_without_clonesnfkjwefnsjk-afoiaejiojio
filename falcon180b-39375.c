//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#define MAX_LINE 1024

// Function to execute a command
void execute_command(char **args) {
    pid_t pid;
    int status;
    if (args[0] == NULL) {
        fprintf(stderr, "Error: No command specified.\n");
        exit(1);
    }
    pid = fork();
    if (pid == -1) {
        fprintf(stderr, "Error: Fork failed.\n");
        exit(1);
    } else if (pid == 0) {
        if (execvp(args[0], args) == -1) {
            fprintf(stderr, "Error: Failed to execute command.\n");
            exit(1);
        }
    } else {
        waitpid(pid, &status, 0);
    }
}

// Function to parse input into command and arguments
void parse_input(char *input, char **args) {
    char *token;
    int argc = 0;
    args[argc++] = strtok(input, " ");
    while ((token = strtok(NULL, " "))!= NULL) {
        args[argc++] = token;
    }
    args[argc] = NULL;
}

// Main function
int main() {
    char input[MAX_LINE];
    char *args[MAX_LINE/2]; // Maximum number of arguments
    while (1) {
        fprintf(stdout, "> ");
        fgets(input, MAX_LINE, stdin);
        parse_input(input, args);
        execute_command(args);
    }
    return 0;
}