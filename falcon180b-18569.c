//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMAND_LENGTH 100
#define MAX_NUM_COMMANDS 50

typedef struct {
    char *command;
    void (*function)(void);
} command_t;

int num_commands = 0;
command_t commands[MAX_NUM_COMMANDS];

void execute_command(char *input) {
    int i;
    for (i = 0; i < num_commands; i++) {
        if (strcmp(input, commands[i].command) == 0) {
            commands[i].function();
            return;
        }
    }
    printf("Invalid command.\n");
}

void turn_on_lights(void) {
    printf("Turning on lights...\n");
}

void turn_off_lights(void) {
    printf("Turning off lights...\n");
}

void set_temperature(char *input) {
    int temperature;
    sscanf(input, "set_temperature %d", &temperature);
    printf("Setting temperature to %d degrees...\n", temperature);
}

void add_command(char *command, void (*function)(void)) {
    if (num_commands >= MAX_NUM_COMMANDS) {
        printf("Maximum number of commands reached.\n");
        return;
    }
    commands[num_commands].command = strdup(command);
    commands[num_commands].function = function;
    num_commands++;
}

int main(void) {
    add_command("turn_on_lights", turn_on_lights);
    add_command("turn_off_lights", turn_off_lights);
    add_command("set_temperature", set_temperature);

    char input[MAX_COMMAND_LENGTH];
    while (1) {
        printf("Enter command: ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';
        execute_command(input);
    }

    return 0;
}