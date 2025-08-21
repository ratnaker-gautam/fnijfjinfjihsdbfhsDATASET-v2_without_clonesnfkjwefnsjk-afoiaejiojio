//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define TRUE 1
#define FALSE 0
#define MAX_COMMANDS 100

typedef struct {
    char *command;
    void (*function)(void);
} command_t;

int num_commands = 0;
command_t commands[MAX_COMMANDS];

void add_command(char *command, void (*function)(void)) {
    if (num_commands >= MAX_COMMANDS) {
        printf("Error: Too many commands.\n");
        return;
    }

    commands[num_commands].command = strdup(command);
    commands[num_commands].function = function;

    num_commands++;
}

void execute_command(char *input) {
    int i;
    char *command;

    for (i = 0; i < num_commands; i++) {
        command = commands[i].command;

        if (strcmp(input, command) == 0) {
            commands[i].function();
            return;
        }
    }

    printf("Invalid command.\n");
}

void turn_on_light(void) {
    printf("Light turned on.\n");
}

void turn_off_light(void) {
    printf("Light turned off.\n");
}

void set_temperature(char *input) {
    int temperature;

    if (sscanf(input, "set temperature %d", &temperature)!= 1) {
        printf("Invalid temperature.\n");
        return;
    }

    printf("Temperature set to %d degrees.\n", temperature);
}

int main(void) {
    add_command("turn on light", turn_on_light);
    add_command("turn off light", turn_off_light);
    add_command("set temperature", set_temperature);

    char input[100];

    while (TRUE) {
        printf("Enter command: ");
        fgets(input, 100, stdin);

        execute_command(input);
    }

    return 0;
}