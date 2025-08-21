//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <wait.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 10
#define DELIM " \t\r\n\a"

char **split_string(char *string);
int execute_command(char **args);

int main() {
    char input[MAX_COMMAND_LENGTH];
    char *token;

    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        token = strtok(input, DELIM);
        if (token == NULL)
            continue;

        char **args = split_string(input);
        int status = execute_command(args);

        if (status == -1) {
            printf("Command not found.\n");
        } else if (WIFEXITED(status)) {
            printf("Command exited with status %d.\n", WEXITSTATUS(status));
        } else if (WIFSIGNALED(status)) {
            printf("Command terminated by signal %d.\n", WTERMSIG(status));
        } else {
            printf("Unknown exit status.\n");
        }

        free(args);
    }

    return 0;
}

char **split_string(char *string) {
    int count = 0;
    char **tokens = malloc(MAX_ARGUMENTS * sizeof(char*));

    char *token = strtok(string, DELIM);
    while (token!= NULL) {
        tokens[count] = token;
        count++;

        if (count >= MAX_ARGUMENTS) {
            printf("Too many arguments.\n");
            exit(1);
        }

        token = strtok(NULL, DELIM);
    }

    tokens[count] = NULL;
    return tokens;
}

int execute_command(char **args) {
    pid_t pid;
    int status;

    if (args[0] == NULL)
        return -1;

    pid = fork();

    if (pid == -1) {
        printf("Fork failed.\n");
        return -1;
    } else if (pid == 0) {
        if (execvp(args[0], args) == -1) {
            printf("Command not found.\n");
            exit(1);
        }
    } else {
        waitpid(pid, &status, 0);
        return status;
    }
}