//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMANDS 100
#define MAX_COMMAND_LENGTH 50
#define MAX_RESPONSE_LENGTH 100

typedef struct {
    char *command;
    void (*function)(char *);
} command_t;

void turn_on_light(char *device) {
    printf("Turning on %s\n", device);
}

void turn_off_light(char *device) {
    printf("Turning off %s\n", device);
}

void set_temperature(char *temperature) {
    printf("Setting temperature to %s\n", temperature);
}

int main() {
    command_t commands[MAX_COMMANDS];
    int num_commands = 0;

    commands[num_commands++] = (command_t){.command = "turn on light",.function = turn_on_light};
    commands[num_commands++] = (command_t){.command = "turn off light",.function = turn_off_light};
    commands[num_commands++] = (command_t){.command = "set temperature",.function = set_temperature};

    char input[MAX_COMMAND_LENGTH];
    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        char *command = strtok(input, " ");
        if (command == NULL) {
            continue;
        }

        for (int i = 0; i < num_commands; i++) {
            if (strcmp(command, commands[i].command) == 0) {
                char *args = strtok(NULL, " ");
                commands[i].function(args);
                break;
            }
        }
    }

    return 0;
}