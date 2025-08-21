//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_LINE 1024

// Function to split a string into tokens
int split(char *line, char **tokens) {
    int count = 0;
    char *token = strtok(line, " ");

    while (token!= NULL) {
        tokens[count++] = token;
        token = strtok(NULL, " ");
    }

    tokens[count] = NULL;
    return count;
}

// Function to execute a command
void execute_command(char **tokens) {
    pid_t pid;
    int status;

    if (tokens[0] == NULL)
        return;

    if (strcmp(tokens[0], "exit") == 0) {
        exit(0);
    } else if (strcmp(tokens[0], "cd") == 0) {
        if (tokens[1] == NULL) {
            fprintf(stderr, "Expected argument to \"cd\"\n");
        } else {
            if (chdir(tokens[1])!= 0) {
                perror("chdir");
            }
        }
    } else {
        pid = fork();

        if (pid == -1) {
            perror("fork");
        } else if (pid > 0) {
            waitpid(pid, &status, 0);
        } else {
            if (execvp(tokens[0], tokens) == -1) {
                perror("execvp");
            }
        }
    }
}

// Function to print the current working directory
void print_cwd(void) {
    char cwd[1024];
    if (getcwd(cwd, sizeof(cwd))!= NULL) {
        printf("Current working directory: %s\n", cwd);
    } else {
        perror("getcwd");
    }
}

// Main function
int main(void) {
    char input[MAX_LINE];
    char *tokens[MAX_LINE / 2];

    while (1) {
        printf("> ");
        fgets(input, MAX_LINE, stdin);

        split(input, tokens);
        execute_command(tokens);
    }

    return 0;
}