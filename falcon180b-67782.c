//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 64
#define DELIM " \t\r\n\a"

char **split_string(char *string);
int execute_command(char **arguments);

int main() {
    char input_buffer[MAX_COMMAND_LENGTH];
    char *token;

    printf("Welcome to the Cheerful Shell!\n");

    while (1) {
        printf("> ");
        fgets(input_buffer, MAX_COMMAND_LENGTH, stdin);

        token = strtok(input_buffer, DELIM);

        if (token == NULL) {
            continue;
        }

        char **arguments = split_string(token);
        int status = execute_command(arguments);

        if (status == 0) {
            printf("\n");
        }
    }

    return 0;
}

char **split_string(char *string) {
    int count = 0;
    char **arguments = malloc(MAX_ARGUMENTS * sizeof(char *));

    char *token = strtok(string, DELIM);

    while (token!= NULL && count < MAX_ARGUMENTS) {
        arguments[count] = token;
        count++;
        token = strtok(NULL, DELIM);
    }

    arguments[count] = NULL;

    return arguments;
}

int execute_command(char **arguments) {
    pid_t pid;
    int status;

    if (arguments[0] == NULL) {
        return 1;
    }

    if (strcmp(arguments[0], "exit") == 0) {
        return 0;
    }

    pid = fork();

    if (pid == -1) {
        perror("fork");
        return 1;
    } else if (pid == 0) {
        if (execvp(arguments[0], arguments) == -1) {
            perror("execvp");
            exit(1);
        }
    } else {
        waitpid(pid, &status, 0);
    }

    return 0;
}