//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <unistd.h>

#define MAX_COMMANDS 10
#define MAX_COMMAND_LENGTH 64

typedef struct {
    char *command;
    void (*function)(char *args);
} command_t;

command_t commands[MAX_COMMANDS];
int num_commands = 0;

void add_command(char *command, void (*function)(char *args)) {
    if (num_commands >= MAX_COMMANDS) {
        printf("Error: Too many commands added\n");
        return;
    }

    commands[num_commands].command = strdup(command);
    commands[num_commands].function = function;

    num_commands++;
}

void execute_command(char *command, char *args) {
    for (int i = 0; i < num_commands; i++) {
        if (strcmp(commands[i].command, command) == 0) {
            commands[i].function(args);
            return;
        }
    }

    printf("Error: Command not found\n");
}

void turn_on_light(char *args) {
    printf("Turning on the light\n");
}

void turn_off_light(char *args) {
    printf("Turning off the light\n");
}

void set_temperature(char *args) {
    printf("Setting temperature to %s\n", args);
}

int main() {
    add_command("turn_on_light", turn_on_light);
    add_command("turn_off_light", turn_off_light);
    add_command("set_temperature", set_temperature);

    char input[256];
    while (true) {
        printf("> ");
        fgets(input, sizeof(input), stdin);

        char *command = strtok(input, " ");
        char *args = strtok(NULL, " ");

        execute_command(command, args);
    }

    return 0;
}