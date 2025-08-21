//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMANDS 100
#define MAX_ARGUMENTS 10
#define MAX_STRING_LENGTH 100

typedef struct {
    char *command;
    void (*function)(char **);
} command_t;

void turn_on_light(char **arguments) {
    printf("Turning on the light.\n");
}

void turn_off_light(char **arguments) {
    printf("Turning off the light.\n");
}

void set_temperature(char **arguments) {
    printf("Setting temperature to %s.\n", arguments[1]);
}

int main() {
    command_t commands[MAX_COMMANDS];
    int num_commands = 0;

    commands[num_commands++] = (command_t){
       .command = "turn_on_light",
       .function = turn_on_light
    };

    commands[num_commands++] = (command_t){
       .command = "turn_off_light",
       .function = turn_off_light
    };

    commands[num_commands++] = (command_t){
       .command = "set_temperature",
       .function = set_temperature
    };

    char input[MAX_STRING_LENGTH];
    char *arguments[MAX_ARGUMENTS];
    int num_arguments = 0;

    while (fgets(input, MAX_STRING_LENGTH, stdin)!= NULL) {
        input[strcspn(input, "\n")] = '\0';

        char *token = strtok(input, " ");
        if (token == NULL) {
            continue;
        }

        if (num_arguments >= MAX_ARGUMENTS) {
            printf("Too many arguments.\n");
            continue;
        }

        arguments[num_arguments++] = token;

        for (int i = 0; i < num_commands; i++) {
            if (strcmp(token, commands[i].command) == 0) {
                commands[i].function(arguments);
                break;
            }
        }
    }

    return 0;
}