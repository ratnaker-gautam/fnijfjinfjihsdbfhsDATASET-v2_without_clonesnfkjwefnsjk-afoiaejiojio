//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define MAX_LINE_SIZE 1024
#define MAX_COMMAND_LINE 1024
#define MAX_ARGS 100

// Function prototypes
int parse_command_line(char *line, char **argv);
int execute_command(char **args);

int main() {
    char input_buffer[MAX_LINE_SIZE];
    char *command_line = NULL;
    char *args[MAX_ARGS];
    int num_args;

    printf("Welcome to the C System boot optimizer!\n");
    printf("Type 'help' for a list of available commands.\n");

    while (fgets(input_buffer, MAX_LINE_SIZE, stdin)!= NULL) {
        if (command_line!= NULL) {
            free(command_line);
            command_line = NULL;
        }

        if (strncmp(input_buffer, "exit", 4) == 0) {
            printf("Exiting...\n");
            break;
        } else if (strncmp(input_buffer, "help", 4) == 0) {
            printf("Available commands:\n");
            printf("  help - Displays this list of commands.\n");
            printf("  exit - Exits the program.\n");
        } else {
            command_line = strdup(input_buffer);
            num_args = parse_command_line(command_line, args);

            if (num_args == 0) {
                printf("Invalid command.\n");
            } else {
                printf("Executing command: ");
                for (int i = 0; i < num_args; i++) {
                    printf("%s ", args[i]);
                }
                printf("\n");
                execute_command(args);
            }
        }
    }

    return 0;
}

int parse_command_line(char *line, char **argv) {
    char *token = strtok(line, " ");
    int num_args = 0;

    while (token!= NULL) {
        argv[num_args] = token;
        num_args++;
        token = strtok(NULL, " ");
    }

    return num_args;
}

int execute_command(char **args) {
    if (strcmp(args[0], "exit") == 0) {
        exit(0);
    } else if (strcmp(args[0], "help") == 0) {
        printf("Available commands:\n");
        printf("  help - Displays this list of commands.\n");
        printf("  exit - Exits the program.\n");
    } else {
        printf("Invalid command: %s\n", args[0]);
    }
}