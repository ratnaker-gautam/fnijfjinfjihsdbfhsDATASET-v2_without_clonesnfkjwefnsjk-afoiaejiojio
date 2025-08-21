//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMANDS 50
#define MAX_COMMAND_LENGTH 50

struct command {
    char *name;
    void (*func)(void);
};

void set_light_color(void) {
    printf("Setting light color...\n");
}

void set_light_brightness(void) {
    printf("Setting light brightness...\n");
}

void turn_on_lights(void) {
    printf("Turning on the lights...\n");
}

void turn_off_lights(void) {
    printf("Turning off the lights...\n");
}

int main(void) {
    struct command commands[MAX_COMMANDS];
    int num_commands = 0;

    commands[num_commands++] = (struct command) {"set_light_color", set_light_color};
    commands[num_commands++] = (struct command) {"set_light_brightness", set_light_brightness};
    commands[num_commands++] = (struct command) {"turn_on_lights", turn_on_lights};
    commands[num_commands++] = (struct command) {"turn_off_lights", turn_off_lights};

    char input[MAX_COMMAND_LENGTH];
    while (1) {
        printf("Enter a command: ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';

        for (int i = 0; i < num_commands; i++) {
            if (strcmp(input, commands[i].name) == 0) {
                commands[i].func();
                break;
            }
        }

        if (strcmp(input, "exit") == 0) {
            break;
        }
    }

    return 0;
}