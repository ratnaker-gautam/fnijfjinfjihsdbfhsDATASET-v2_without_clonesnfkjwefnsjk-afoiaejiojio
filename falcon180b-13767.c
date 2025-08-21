//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_COMMANDS 100
#define MAX_ARGUMENTS 10
#define MAX_ARGUMENT_LENGTH 50

typedef struct {
    char *command;
    void (*function)(char **);
} command_t;

command_t commands[MAX_COMMANDS];
int num_commands = 0;

void add_command(char *command, void (*function)(char **)) {
    if (num_commands >= MAX_COMMANDS) {
        printf("Error: Maximum number of commands reached\n");
        return;
    }

    commands[num_commands].command = strdup(command);
    commands[num_commands].function = function;

    num_commands++;
}

void execute_command(char *input) {
    char *command = strtok(input, " ");
    int num_arguments = 0;
    char *arguments[MAX_ARGUMENTS];

    while (command!= NULL && num_arguments < MAX_ARGUMENTS) {
        if (num_arguments == 0 && strcmp(command, "help") == 0) {
            printf("Available commands:\n");
            for (int i = 0; i < num_commands; i++) {
                printf("%s\n", commands[i].command);
            }
            return;
        }

        arguments[num_arguments] = strdup(command);
        command = strtok(NULL, " ");
        num_arguments++;
    }

    if (num_arguments > 0) {
        for (int i = 0; i < num_commands; i++) {
            if (strcmp(commands[i].command, arguments[0]) == 0) {
                commands[i].function(arguments);
                return;
            }
        }
    }

    printf("Invalid command\n");
}

void turn_on_lights(char **arguments) {
    printf("Turning on lights\n");
}

void turn_off_lights(char **arguments) {
    printf("Turning off lights\n");
}

void set_temperature(char **arguments) {
    printf("Setting temperature to %s\n", arguments[1]);
}

int main() {
    add_command("turn on lights", turn_on_lights);
    add_command("turn off lights", turn_off_lights);
    add_command("set temperature", set_temperature);

    char input[MAX_ARGUMENT_LENGTH];
    while (true) {
        printf("Enter command: ");
        fgets(input, MAX_ARGUMENT_LENGTH, stdin);
        execute_command(input);
    }

    return 0;
}