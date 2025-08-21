//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMANDS 20
#define MAX_COMMAND_LENGTH 50

struct command {
    char *name;
    void (*function)();
};

void turn_on_light() {
    printf("Light turned on.\n");
}

void turn_off_light() {
    printf("Light turned off.\n");
}

void open_door() {
    printf("Door opened.\n");
}

void close_door() {
    printf("Door closed.\n");
}

void set_temperature(int temperature) {
    printf("Temperature set to %d degrees.\n", temperature);
}

int main() {
    char input[MAX_COMMAND_LENGTH];
    struct command commands[MAX_COMMANDS];
    int num_commands = 0;

    commands[num_commands].name = "turn_on_light";
    commands[num_commands].function = turn_on_light;
    num_commands++;

    commands[num_commands].name = "turn_off_light";
    commands[num_commands].function = turn_off_light;
    num_commands++;

    commands[num_commands].name = "open_door";
    commands[num_commands].function = open_door;
    num_commands++;

    commands[num_commands].name = "close_door";
    commands[num_commands].function = close_door;
    num_commands++;

    commands[num_commands].name = "set_temperature";
    commands[num_commands].function = set_temperature;
    num_commands++;

    while (1) {
        printf("Enter a command: ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        for (int i = 0; i < num_commands; i++) {
            if (strcmp(input, commands[i].name) == 0) {
                commands[i].function();
            }
        }
    }

    return 0;
}