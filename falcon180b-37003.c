//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMANDS 10
#define MAX_COMMAND_LENGTH 20

typedef struct {
    char *command;
    void (*function)(void);
} command_t;

void turn_on_lights(void) {
    printf("Turning on the lights.\n");
}

void turn_off_lights(void) {
    printf("Turning off the lights.\n");
}

void set_temperature(int temperature) {
    printf("Setting temperature to %d degrees.\n", temperature);
}

int main(void) {
    command_t commands[MAX_COMMANDS];
    int num_commands = 0;

    commands[num_commands++] = (command_t){
       .command = "turn_on_lights",
       .function = turn_on_lights
    };

    commands[num_commands++] = (command_t){
       .command = "turn_off_lights",
       .function = turn_off_lights
    };

    commands[num_commands++] = (command_t){
       .command = "set_temperature",
       .function = set_temperature
    };

    char input[MAX_COMMAND_LENGTH];

    while (1) {
        printf("Enter command: ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        char *command = strtok(input, " ");
        if (command == NULL) {
            continue;
        }

        for (int i = 0; i < num_commands; i++) {
            if (strcmp(command, commands[i].command) == 0) {
                commands[i].function();
                break;
            }
        }
    }

    return 0;
}