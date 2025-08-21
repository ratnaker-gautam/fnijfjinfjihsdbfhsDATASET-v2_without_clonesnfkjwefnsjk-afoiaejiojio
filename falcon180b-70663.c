//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 10
#define DELIM " \t\r\n\a"

char **split_string(char *str);
int execute_command(char **args);

int main() {
    char input[MAX_COMMAND_LENGTH];
    char **args;

    printf("Welcome to the Shell!\n");

    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        args = split_string(input);
        if (args[0] == NULL)
            continue;

        execute_command(args);
    }

    return 0;
}

char **split_string(char *str) {
    int count = 0;
    char *token;
    char **tokens = malloc(MAX_ARGUMENTS * sizeof(char *));

    if (tokens == NULL) {
        printf("Error: Out of memory.\n");
        exit(1);
    }

    tokens[count] = strtok(str, DELIM);
    while (tokens[count]!= NULL && count < MAX_ARGUMENTS - 1) {
        count++;
        tokens[count] = strtok(NULL, DELIM);
    }
    tokens[count] = NULL;

    return tokens;
}

int execute_command(char **args) {
    if (args[0] == NULL)
        return 1;

    if (strcmp(args[0], "exit") == 0) {
        printf("Exiting...\n");
        return 0;
    } else if (strcmp(args[0], "cd") == 0) {
        if (args[1] == NULL) {
            printf("Error: Directory not specified.\n");
        } else {
            if (chdir(args[1])!= 0) {
                perror("Error");
            }
        }
    } else {
        pid_t pid;
        int status;

        pid = fork();
        if (pid == -1) {
            perror("Error");
        } else if (pid == 0) {
            execvp(args[0], args);
            perror("Error");
            exit(1);
        } else {
            waitpid(pid, &status, 0);
        }
    }

    return 1;
}