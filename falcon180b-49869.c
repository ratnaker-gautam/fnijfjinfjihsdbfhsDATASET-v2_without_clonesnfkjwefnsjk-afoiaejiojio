//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_COMMAND_LENGTH 50

typedef struct {
    char *command;
    void (*callback)(void);
} command_t;

void turn_on_lights(void) {
    printf("Turning on lights...\n");
}

void turn_off_lights(void) {
    printf("Turning off lights...\n");
}

void set_light_brightness(int brightness) {
    printf("Setting light brightness to %d...\n", brightness);
}

void set_light_color(char *color) {
    printf("Setting light color to %s...\n", color);
}

int main(void) {
    command_t commands[] = {
        {"turn_on_lights", turn_on_lights},
        {"turn_off_lights", turn_off_lights},
        {"set_light_brightness", set_light_brightness},
        {"set_light_color", set_light_color},
        {NULL, NULL}
    };

    char input[MAX_COMMAND_LENGTH];
    while (true) {
        printf("Enter a command: ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';

        command_t *command = commands;
        while (command->command!= NULL) {
            if (strcmp(command->command, input) == 0) {
                command->callback();
                break;
            }
            command++;
        }
    }

    return 0;
}