//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMANDS 10
#define MAX_COMMAND_LENGTH 100

typedef struct {
    char *command;
    int (*function)(char *);
} command_t;

void move_forward(char *args) {
    printf("Moving forward...\n");
}

void turn_left(char *args) {
    printf("Turning left...\n");
}

void turn_right(char *args) {
    printf("Turning right...\n");
}

void stop(char *args) {
    printf("Stopping...\n");
}

int main() {
    command_t commands[MAX_COMMANDS] = {
        {"move_forward", move_forward},
        {"turn_left", turn_left},
        {"turn_right", turn_right},
        {"stop", stop}
    };

    char input[MAX_COMMAND_LENGTH];
    int num_commands = 0;

    printf("Welcome to the remote control vehicle simulator!\n");
    printf("Enter 'help' for a list of commands.\n");

    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        char *token = strtok(input, " ");
        if (token == NULL) {
            continue;
        }

        if (strcmp(token, "help") == 0) {
            printf("Available commands:\n");
            for (int i = 0; i < num_commands; i++) {
                printf("%s\n", commands[i].command);
            }
        } else if (strcmp(token, "quit") == 0) {
            break;
        } else {
            for (int i = 0; i < num_commands; i++) {
                if (strcmp(token, commands[i].command) == 0) {
                    char *args = strtok(NULL, " ");
                    if (args == NULL) {
                        commands[i].function("");
                    } else {
                        commands[i].function(args);
                    }
                    break;
                }
            }
        }
    }

    return 0;
}