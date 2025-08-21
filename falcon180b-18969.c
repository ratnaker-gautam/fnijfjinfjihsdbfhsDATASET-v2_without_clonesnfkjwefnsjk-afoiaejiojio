//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>

#define MAX_LINE_SIZE 1024
#define MAX_COMMAND_ARGUMENTS 10
#define DELIM " \t\r\n\a"

char **split_line(char *line);
int execute_command(char **args);

int main() {
    char input_buffer[MAX_LINE_SIZE];
    char **command_arguments;

    printf("Welcome to the Basic Unix-like Shell!\n");

    while (1) {
        printf("> ");
        fgets(input_buffer, MAX_LINE_SIZE, stdin);

        command_arguments = split_line(input_buffer);

        if (command_arguments == NULL) {
            printf("Error: Invalid input.\n");
            continue;
        }

        int result = execute_command(command_arguments);

        if (result == -1) {
            printf("Error: Command not found.\n");
        } else if (result == -2) {
            printf("Error: Invalid argument(s).\n");
        } else if (result == -3) {
            printf("Error: Permission denied.\n");
        }
    }

    return 0;
}

char **split_line(char *line) {
    char delimiter = '\0';
    char *token = strtok(line, DELIM);
    int count = 0;
    char **arguments = malloc(MAX_COMMAND_ARGUMENTS * sizeof(char *));

    if (arguments == NULL) {
        return NULL;
    }

    while (token!= NULL) {
        arguments[count] = malloc(strlen(token) + 1);

        if (arguments[count] == NULL) {
            for (int i = 0; i < count; i++) {
                free(arguments[i]);
            }
            free(arguments);
            return NULL;
        }

        strcpy(arguments[count], token);
        count++;
        token = strtok(NULL, DELIM);
    }

    arguments[count] = NULL;
    return arguments;
}

int execute_command(char **args) {
    if (args[0] == NULL) {
        return -1;
    }

    if (strcmp(args[0], "exit") == 0) {
        return 0;
    } else if (strcmp(args[0], "cd") == 0) {
        if (args[1] == NULL) {
            return -2;
        }

        if (chdir(args[1]) == -1) {
            perror("chdir");
            return -3;
        }
    } else {
        return -1;
    }
}