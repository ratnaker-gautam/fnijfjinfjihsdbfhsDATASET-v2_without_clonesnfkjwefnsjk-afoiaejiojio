//Falcon-180B DATASET v1.0 Category: System administration ; Style: immersive
#include <stdio.h>
#include <stdlib.h>

#define MAX_COMMANDS 10
#define MAX_ARGUMENTS 10
#define MAX_PATH 100

typedef struct {
    char command[MAX_COMMANDS];
    char argument[MAX_ARGUMENTS][MAX_PATH];
    int num_arguments;
} command_t;

int main(int argc, char *argv[]) {
    int num_commands = 0;
    command_t commands[MAX_COMMANDS];

    char input[MAX_PATH];
    char *token;

    printf("Welcome to the command line interface.\n");

    while (fgets(input, MAX_PATH, stdin)!= NULL) {
        token = strtok(input, " ");

        if (token == NULL) {
            continue;
        }

        if (strlen(token) == 0) {
            continue;
        }

        if (num_commands == MAX_COMMANDS) {
            printf("Error: Maximum number of commands reached.\n");
            exit(1);
        }

        strcpy(commands[num_commands].command, token);
        commands[num_commands].num_arguments = 0;
        num_commands++;
    }

    for (int i = 0; i < num_commands; i++) {
        token = strtok(NULL, " ");

        while (token!= NULL) {
            if (strlen(token) == 0) {
                break;
            }

            if (commands[i].num_arguments == MAX_ARGUMENTS) {
                printf("Error: Maximum number of arguments reached.\n");
                exit(1);
            }

            strcpy(commands[i].argument[commands[i].num_arguments], token);
            commands[i].num_arguments++;

            token = strtok(NULL, " ");
        }
    }

    for (int i = 0; i < num_commands; i++) {
        printf("Command: %s\n", commands[i].command);

        for (int j = 0; j < commands[i].num_arguments; j++) {
            printf("Argument %d: %s\n", j + 1, commands[i].argument[j]);
        }

        printf("\n");
    }

    return 0;
}