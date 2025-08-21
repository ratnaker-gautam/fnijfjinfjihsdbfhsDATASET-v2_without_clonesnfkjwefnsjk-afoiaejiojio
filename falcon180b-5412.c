//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_SIZE 1000
#define MAX_COMMAND_ARGUMENTS 20
#define MAX_COMMAND_LENGTH 100
#define DELIM " "

typedef struct command {
    char *name;
    void (*function)(char **);
} Command;

void echo(char **args) {
    int i;
    for (i = 0; args[i]!= NULL; i++) {
        printf("%s ", args[i]);
    }
    printf("\n");
}

void exit_shell(char **args) {
    exit(0);
}

void help(char **args) {
    printf("Available commands:\n");
    printf("  echo\n");
    printf("  exit\n");
    printf("  help\n");
}

int main() {
    char input[MAX_LINE_SIZE];
    char *token;
    Command commands[] = {{"echo", &echo}, {"exit", &exit_shell}, {"help", &help}};
    int num_commands = sizeof(commands) / sizeof(Command);

    printf("Welcome to the shell!\n");

    while (1) {
        printf("> ");
        fgets(input, MAX_LINE_SIZE, stdin);
        token = strtok(input, DELIM);

        if (token == NULL) {
            continue;
        }

        int i;
        for (i = 0; i < num_commands; i++) {
            if (strcmp(token, commands[i].name) == 0) {
                int num_arguments = 0;
                char *arguments[MAX_COMMAND_ARGUMENTS];

                token = strtok(NULL, DELIM);
                while (token!= NULL && num_arguments < MAX_COMMAND_ARGUMENTS) {
                    arguments[num_arguments++] = token;
                    token = strtok(NULL, DELIM);
                }

                commands[i].function(arguments);
                break;
            }
        }

        if (i == num_commands) {
            printf("Invalid command.\n");
        }
    }

    return 0;
}