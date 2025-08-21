//Falcon-180B DATASET v1.0 Category: System administration ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMANDS 10
#define MAX_ARGUMENTS 10
#define MAX_COMMAND_LENGTH 80
#define MAX_ARGUMENT_LENGTH 80

typedef struct {
    char command[MAX_COMMAND_LENGTH];
    char argument[MAX_ARGUMENT_LENGTH];
} command_t;

int main() {
    int num_commands = 0;
    int i = 0;
    command_t commands[MAX_COMMANDS];
    char input[MAX_COMMAND_LENGTH];

    printf("Welcome to the command interpreter!\n");
    printf("Enter commands and arguments in the following format:\n");
    printf("COMMAND ARGUMENT1 ARGUMENT2...\n");
    printf("Press enter after each command.\n");

    while (fgets(input, MAX_COMMAND_LENGTH, stdin)) {
        if (num_commands >= MAX_COMMANDS) {
            printf("Error: Maximum number of commands reached.\n");
            break;
        }
        commands[num_commands].command[0] = '\0';
        strncpy(commands[num_commands].command, input, strlen(input)-1);
        commands[num_commands].argument[0] = '\0';
        i = 0;
        while (input[i]!= '\n' && input[i]!= '\0') {
            if (i >= MAX_ARGUMENT_LENGTH) {
                printf("Error: Maximum argument length reached.\n");
                break;
            }
            strncat(commands[num_commands].argument, &input[i], 1);
            i++;
        }
        num_commands++;
    }

    for (i = 0; i < num_commands; i++) {
        printf("Command %d: %s\n", i+1, commands[i].command);
        printf("Argument: %s\n", commands[i].argument);
    }

    return 0;
}