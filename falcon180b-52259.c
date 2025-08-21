//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_COMMANDS 10
#define MAX_COMMAND_LENGTH 50

typedef struct {
    char *command;
    bool (*function)(char *args);
} command_t;

bool turn_on_light(char *args) {
    printf("Turning on the light.\n");
    return true;
}

bool turn_off_light(char *args) {
    printf("Turning off the light.\n");
    return true;
}

bool set_temperature(char *args) {
    printf("Setting temperature to %s.\n", args);
    return true;
}

void print_help() {
    printf("Available commands:\n");
    printf("  turn_on_light\n");
    printf("  turn_off_light\n");
    printf("  set_temperature\n");
}

int main() {
    command_t commands[MAX_COMMANDS];
    int num_commands = 0;

    commands[num_commands++] = (command_t) {
       .command = "turn_on_light",
       .function = turn_on_light
    };

    commands[num_commands++] = (command_t) {
       .command = "turn_off_light",
       .function = turn_off_light
    };

    commands[num_commands++] = (command_t) {
       .command = "set_temperature",
       .function = set_temperature
    };

    char input[MAX_COMMAND_LENGTH];
    while (true) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';

        char *command = strtok(input, " ");
        if (command == NULL) continue;

        for (int i = 0; i < num_commands; i++) {
            if (strcmp(command, commands[i].command) == 0) {
                char *args = strtok(NULL, " ");
                if (args == NULL) {
                    printf("Usage: %s <args>\n", command);
                } else {
                    commands[i].function(args);
                }
                break;
            }
        }
    }

    return 0;
}