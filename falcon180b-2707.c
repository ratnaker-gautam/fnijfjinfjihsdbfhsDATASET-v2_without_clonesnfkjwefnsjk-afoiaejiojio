//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 1024
#define DELIM " \t\r\n\a"

char **split_string(char *string, char delimiter);
int execute_command(char **arguments);

int main(int argc, char **argv) {
    char input_buffer[MAX_COMMAND_LENGTH];
    char *token;

    printf("Welcome to the Cryptic Shell!\n");

    while (1) {
        printf("> ");
        fgets(input_buffer, MAX_COMMAND_LENGTH, stdin);

        token = strtok(input_buffer, DELIM);
        if (token == NULL)
            continue;

        char **arguments = split_string(token, DELIM);
        int status = execute_command(arguments);

        if (status == 1)
            printf("Command not found.\n");
    }

    return 0;
}

char **split_string(char *string, char delimiter) {
    int count = 0;
    char **tokens = malloc(sizeof(char *) * MAX_ARGUMENTS);

    char *token = strtok(string, delimiter);
    while (token!= NULL) {
        tokens[count] = token;
        count++;
        token = strtok(NULL, delimiter);
    }
    tokens[count] = NULL;

    return tokens;
}

int execute_command(char **arguments) {
    if (arguments[0] == NULL)
        return 1;

    if (strcmp(arguments[0], "exit") == 0) {
        return 0;
    } else if (strcmp(arguments[0], "cd") == 0) {
        if (arguments[1] == NULL) {
            printf("Usage: cd [directory]\n");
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
        printf("Command not found.\n");
    }

    return 0;
}