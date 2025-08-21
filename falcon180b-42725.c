//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMANDS 10
#define MAX_COMMAND_LENGTH 20

typedef struct {
    char command[MAX_COMMAND_LENGTH];
    void (*function)(void);
} command_t;

void turn_on_light(void) {
    printf("Turning on the light\n");
}

void turn_off_light(void) {
    printf("Turning off the light\n");
}

void set_brightness(int level) {
    printf("Setting brightness to %d\n", level);
}

int main() {
    int num_commands = 0;
    command_t commands[MAX_COMMANDS];

    // Add commands
    strcpy(commands[num_commands++].command, "turn on");
    commands[num_commands - 1].function = turn_on_light;

    strcpy(commands[num_commands++].command, "turn off");
    commands[num_commands - 1].function = turn_off_light;

    strcpy(commands[num_commands++].command, "set brightness");
    commands[num_commands - 1].function = set_brightness;

    // Example usage
    char input[MAX_COMMAND_LENGTH];
    while (1) {
        printf("Enter command: ");
        scanf("%s", input);

        for (int i = 0; i < num_commands; i++) {
            if (strcmp(input, commands[i].command) == 0) {
                commands[i].function();
            }
        }

        if (strcmp(input, "exit") == 0) {
            break;
        }
    }

    return 0;
}