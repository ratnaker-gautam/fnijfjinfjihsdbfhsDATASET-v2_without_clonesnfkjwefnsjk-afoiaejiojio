//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 256
#define DELIM " \t\r\n\a"

char **split_string(char *string, int *argc) {
    int length = strlen(string);
    int i = 0;
    char **arguments = malloc(MAX_ARGUMENTS * sizeof(char*));

    while (i < length) {
        if (isspace(string[i])) {
            string[i] = '\0';
            i++;
        } else {
            char *argument = malloc(strlen(&string[i]) + 1);
            strcpy(argument, &string[i]);
            *(arguments + (*argc)) = argument;
            (*argc)++;
            i += strlen(argument) + 1;
        }
    }

    return arguments;
}

int execute_command(char **arguments) {
    pid_t pid;
    int status;

    if (arguments[0] == NULL) {
        return 1;
    }

    pid = fork();

    if (pid == 0) {
        if (execvp(arguments[0], arguments) == -1) {
            perror("Error");
            exit(1);
        }
    } else if (pid < 0) {
        perror("Error");
    } else {
        waitpid(pid, &status, 0);
    }

    return 0;
}

int main(int argc, char **argv) {
    char input[MAX_COMMAND_LENGTH];
    char **arguments = NULL;
    int argument_count = 0;

    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        arguments = split_string(input, &argument_count);

        if (argument_count == 0) {
            continue;
        }

        execute_command(arguments);

        for (int i = 0; i < argument_count; i++) {
            free(arguments[i]);
        }
        free(arguments);
        arguments = NULL;
    }

    return 0;
}