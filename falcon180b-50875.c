//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 100
#define DELIM " \t\r\n\a"

char **split_string(char *string) {
    int count = 0;
    char **tokens = malloc(MAX_ARGUMENTS * sizeof(char*));
    char *token = strtok(string, DELIM);

    while (token!= NULL) {
        tokens[count] = strdup(token);
        count++;
        token = strtok(NULL, DELIM);
    }
    tokens[count] = NULL;

    return tokens;
}

void execute_command(char **arguments) {
    if (arguments[0] == NULL)
        return;

    pid_t pid;
    int status;

    if (strcmp(arguments[0], "exit") == 0) {
        exit(0);
    } else if (strcmp(arguments[0], "cd") == 0) {
        if (arguments[1] == NULL) {
            fprintf(stderr, "Expected argument to 'cd'\n");
        } else {
            if (chdir(arguments[1])!= 0) {
                perror("chdir");
            }
        }
    } else if (strcmp(arguments[0], "pwd") == 0) {
        char cwd[1024];
        if (getcwd(cwd, sizeof(cwd))!= NULL) {
            printf("%s\n", cwd);
        } else {
            perror("getcwd");
        }
    } else {
        pid = fork();

        if (pid == 0) {
            if (execvp(arguments[0], arguments) == -1) {
                perror("execvp");
            }
        } else if (pid < 0) {
            fprintf(stderr, "Fork failed\n");
        } else {
            waitpid(pid, &status, 0);
        }
    }
}

void loop(void) {
    char input[MAX_COMMAND_LENGTH];
    printf("> ");
    fgets(input, MAX_COMMAND_LENGTH, stdin);

    char **arguments = split_string(input);
    execute_command(arguments);

    for (int i = 0; arguments[i]!= NULL; i++) {
        free(arguments[i]);
    }
    free(arguments);
}

int main(void) {
    loop();

    return 0;
}