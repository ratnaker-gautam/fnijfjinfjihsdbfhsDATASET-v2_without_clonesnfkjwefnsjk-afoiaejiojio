//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMANDS 100

typedef struct {
    char *command;
    void (*function)(void);
} command_t;

void turn_on_light(void) {
    printf("Turning on the light.\n");
}

void turn_off_light(void) {
    printf("Turning off the light.\n");
}

void open_door(void) {
    printf("Opening the door.\n");
}

void close_door(void) {
    printf("Closing the door.\n");
}

void set_temperature(void) {
    printf("Setting the temperature.\n");
}

int main(int argc, char *argv[]) {
    int num_commands = 0;
    command_t commands[MAX_COMMANDS];

    commands[num_commands].command = "turn on light";
    commands[num_commands].function = turn_on_light;
    num_commands++;

    commands[num_commands].command = "turn off light";
    commands[num_commands].function = turn_off_light;
    num_commands++;

    commands[num_commands].command = "open door";
    commands[num_commands].function = open_door;
    num_commands++;

    commands[num_commands].command = "close door";
    commands[num_commands].function = close_door;
    num_commands++;

    commands[num_commands].command = "set temperature";
    commands[num_commands].function = set_temperature;
    num_commands++;

    char input[100];
    while (1) {
        printf("Enter a command: ");
        fgets(input, 100, stdin);
        input[strcspn(input, "\n")] = '\0';

        for (int i = 0; i < num_commands; i++) {
            if (strcmp(input, commands[i].command) == 0) {
                commands[i].function();
                break;
            }
        }
    }

    return 0;
}