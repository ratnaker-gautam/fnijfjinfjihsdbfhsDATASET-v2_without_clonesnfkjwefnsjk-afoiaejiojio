//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMANDS 10
#define MAX_COMMAND_LENGTH 20

typedef struct {
    char command[MAX_COMMAND_LENGTH];
    void (*function)();
} command_t;

void turn_on_light(void) {
    printf("Turning on the light!\n");
}

void turn_off_light(void) {
    printf("Turning off the light!\n");
}

void set_light_brightness(int brightness) {
    printf("Setting light brightness to %d!\n", brightness);
}

void set_light_color(char* color) {
    printf("Setting light color to %s!\n", color);
}

int main(int argc, char** argv) {
    int num_commands = 0;
    command_t commands[MAX_COMMANDS];

    strcpy(commands[num_commands].command, "turn_on_light");
    commands[num_commands].function = turn_on_light;
    num_commands++;

    strcpy(commands[num_commands].command, "turn_off_light");
    commands[num_commands].function = turn_off_light;
    num_commands++;

    strcpy(commands[num_commands].command, "set_brightness");
    commands[num_commands].function = set_light_brightness;
    num_commands++;

    strcpy(commands[num_commands].command, "set_color");
    commands[num_commands].function = set_light_color;
    num_commands++;

    while (1) {
        printf("Enter a command: ");
        char input[MAX_COMMAND_LENGTH];
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        char* token = strtok(input, " ");
        while (token!= NULL) {
            int i;
            for (i = 0; i < num_commands; i++) {
                if (strcmp(token, commands[i].command) == 0) {
                    commands[i].function();
                    break;
                }
            }
            if (i == num_commands) {
                printf("Invalid command.\n");
            }
            token = strtok(NULL, " ");
        }
    }

    return 0;
}