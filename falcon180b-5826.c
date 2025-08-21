//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 10
#define DELIM " \t\r\n\a"

char **split_string(char *string);
int execute_command(char **arguments);
void print_prompt(char *username);

int main() {
    char input[MAX_COMMAND_LENGTH];
    char *username = "user";
    char **arguments;
    int status;

    printf("Welcome, %s!\n", username);

    while (1) {
        print_prompt(username);
        fgets(input, MAX_COMMAND_LENGTH, stdin);
        arguments = split_string(input);

        status = execute_command(arguments);

        if (status == 1) {
            printf("Exiting shell...\n");
            break;
        }
    }

    return 0;
}

char **split_string(char *string) {
    int count = 0;
    char **tokens = malloc(MAX_ARGUMENTS * sizeof(char *));
    char *token = strtok(string, DELIM);

    while (token!= NULL && count < MAX_ARGUMENTS) {
        tokens[count] = token;
        count++;
        token = strtok(NULL, DELIM);
    }

    tokens[count] = NULL;
    return tokens;
}

int execute_command(char **arguments) {
    pid_t pid;
    int status;

    if (arguments[0] == NULL) {
        return 0;
    }

    if (strcmp(arguments[0], "exit") == 0) {
        return 1;
    } else if (strcmp(arguments[0], "cd") == 0) {
        if (arguments[1] == NULL) {
            fprintf(stderr, "Expected argument for \"cd\" command.\n");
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
            execvp(arguments[0], arguments);
            perror("execvp");
            exit(1);
        } else if (pid < 0) {
            fprintf(stderr, "Error forking process.\n");
        } else {
            waitpid(pid, &status, 0);
        }
    }

    return 0;
}

void print_prompt(char *username) {
    printf("%s@shell: ", username);
}