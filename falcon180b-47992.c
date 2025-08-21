//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMANDS 10
#define MAX_COMMAND_LENGTH 20

struct command {
    char *name;
    void (*function)();
};

void turn_on_lights() {
    printf("Turning on the lights!\n");
}

void turn_off_lights() {
    printf("Turning off the lights!\n");
}

void set_brightness(int level) {
    printf("Setting brightness to %d\n", level);
}

int main() {
    struct command commands[MAX_COMMANDS];
    int num_commands = 0;

    commands[num_commands].name = "turn on lights";
    commands[num_commands].function = turn_on_lights;
    num_commands++;

    commands[num_commands].name = "turn off lights";
    commands[num_commands].function = turn_off_lights;
    num_commands++;

    commands[num_commands].name = "set brightness";
    commands[num_commands].function = set_brightness;
    num_commands++;

    char input[MAX_COMMAND_LENGTH];
    while (1) {
        printf("Enter a command: ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        input[strcspn(input, "\n")] = '\0'; // remove newline character

        for (int i = 0; i < num_commands; i++) {
            if (strcmp(input, commands[i].name) == 0) {
                commands[i].function();
            }
        }

        if (strcmp(input, "quit") == 0) {
            break;
        }
    }

    return 0;
}