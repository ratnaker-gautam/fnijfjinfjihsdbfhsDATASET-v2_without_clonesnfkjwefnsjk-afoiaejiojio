//Falcon-180B DATASET v1.0 Category: System administration ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMAND_LENGTH 80
#define MAX_ARGUMENTS 10

// Function prototypes
int execute_command(char **args);
int is_valid_command(char *command);
int get_arguments(char *input, char **args);

int main() {
    char input[MAX_COMMAND_LENGTH];
    char *args[MAX_ARGUMENTS];
    int num_args;

    printf("Enter your commands, sweet Juliet.\n");

    while (fgets(input, MAX_COMMAND_LENGTH, stdin)!= NULL) {
        num_args = get_arguments(input, args);

        if (is_valid_command(input)) {
            execute_command(args);
        } else {
            printf("Invalid command, my love.\n");
        }
    }

    return 0;
}

int execute_command(char **args) {
    if (strcmp(args[0], "ls") == 0) {
        printf("Listing files and directories...\n");
    } else if (strcmp(args[0], "cd") == 0) {
        printf("Changing directory...\n");
    } else if (strcmp(args[0], "mkdir") == 0) {
        printf("Creating directory...\n");
    } else if (strcmp(args[0], "rm") == 0) {
        printf("Removing file...\n");
    } else if (strcmp(args[0], "touch") == 0) {
        printf("Creating file...\n");
    } else {
        printf("Command not recognized, dearest Romeo.\n");
    }
}

int is_valid_command(char *command) {
    if (strcmp(command, "ls") == 0 ||
        strcmp(command, "cd") == 0 ||
        strcmp(command, "mkdir") == 0 ||
        strcmp(command, "rm") == 0 ||
        strcmp(command, "touch") == 0) {
        return 1;
    } else {
        return 0;
    }
}

int get_arguments(char *input, char **args) {
    int num_args = 0;
    char *token;

    token = strtok(input, " ");

    while (token!= NULL) {
        args[num_args] = token;
        num_args++;

        if (num_args >= MAX_ARGUMENTS) {
            break;
        }

        token = strtok(NULL, " ");
    }

    return num_args;
}