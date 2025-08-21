//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMANDS 100
#define MAX_ARGS 50
#define MAX_LINE_LENGTH 1024

typedef struct {
    char *command;
    char *args[MAX_ARGS];
    int num_args;
} command_t;

int num_commands = 0;
command_t commands[MAX_COMMANDS];

int main() {
    char line[MAX_LINE_LENGTH];
    char *token;
    int i, j;

    printf("Enter commands (type 'done' when finished):\n");
    fgets(line, MAX_LINE_LENGTH, stdin);

    while (strcmp(line, "done")!= 0) {
        token = strtok(line, " ");
        commands[num_commands].command = token;
        commands[num_commands].num_args = 0;

        while ((token = strtok(NULL, " "))!= NULL) {
            if (commands[num_commands].num_args >= MAX_ARGS) {
                printf("Error: too many arguments for command '%s'\n", commands[num_commands].command);
                exit(1);
            }

            commands[num_commands].args[commands[num_commands].num_args++] = token;
        }

        num_commands++;

        printf("Enter commands (type 'done' when finished):\n");
        fgets(line, MAX_LINE_LENGTH, stdin);
    }

    printf("Commands entered:\n");
    for (i = 0; i < num_commands; i++) {
        printf("Command %d: %s\n", i, commands[i].command);
        for (j = 0; j < commands[i].num_args; j++) {
            printf("  Argument %d: %s\n", j, commands[i].args[j]);
        }
    }

    return 0;
}