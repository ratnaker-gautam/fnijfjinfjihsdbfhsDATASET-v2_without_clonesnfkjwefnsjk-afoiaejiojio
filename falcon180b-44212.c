//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 10
#define DELIM " \t\r\n\a"

char **split_string(char *string) {
    int count = 0, i = 0;
    char **tokens = malloc(MAX_ARGUMENTS * sizeof(char *));
    char *token;

    while ((token = strtok(string, DELIM))) {
        tokens[count++] = token;
        if (count >= MAX_ARGUMENTS) {
            printf("Too many arguments.\n");
            exit(1);
        }
    }
    tokens[count] = NULL;

    return tokens;
}

int execute_command(char **tokens) {
    if (tokens[0] == NULL) {
        return 1;
    }

    pid_t pid;
    int status;

    if (strcmp(tokens[0], "exit") == 0) {
        return 0;
    } else if (strcmp(tokens[0], "cd") == 0) {
        if (tokens[1] == NULL) {
            printf("Expected argument to 'cd'.\n");
            return 1;
        }
        if (chdir(tokens[1])!= 0) {
            perror("chdir");
            return 1;
        }
    } else if (strcmp(tokens[0], "pwd") == 0) {
        char cwd[1024];
        if (getcwd(cwd, sizeof(cwd))!= NULL) {
            printf("%s\n", cwd);
        } else {
            perror("getcwd");
        }
    } else {
        pid = fork();

        if (pid == 0) {
            if (execvp(tokens[0], tokens) == -1) {
                perror("execvp");
                exit(1);
            }
        } else if (pid < 0) {
            perror("fork");
        } else {
            waitpid(pid, &status, 0);
        }
    }

    return 0;
}

void loop(void) {
    char input[MAX_COMMAND_LENGTH];
    printf("> ");
    fgets(input, MAX_COMMAND_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0';

    char **tokens = split_string(input);
    execute_command(tokens);
}

int main(void) {
    loop();

    return 0;
}