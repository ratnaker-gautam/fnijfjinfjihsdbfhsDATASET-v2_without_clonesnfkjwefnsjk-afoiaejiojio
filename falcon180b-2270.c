//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMANDS 100
#define MAX_FAN_SPEED 5
#define MAX_LIGHT_BRIGHTNESS 100

struct command {
    char *name;
    void (*function)(void);
};

void turn_on_light(void) {
    printf("Turning on the light.\n");
}

void turn_off_light(void) {
    printf("Turning off the light.\n");
}

void set_light_brightness(int brightness) {
    printf("Setting light brightness to %d.\n", brightness);
}

void turn_on_fan(int speed) {
    printf("Turning on the fan at speed %d.\n", speed);
}

void turn_off_fan(void) {
    printf("Turning off the fan.\n");
}

void set_fan_speed(int speed) {
    printf("Setting fan speed to %d.\n", speed);
}

int main(int argc, char *argv[]) {
    struct command commands[MAX_COMMANDS];
    int num_commands = 0;

    commands[num_commands++] = (struct command) {
       .name = "turn_on_light",
       .function = turn_on_light
    };

    commands[num_commands++] = (struct command) {
       .name = "turn_off_light",
       .function = turn_off_light
    };

    commands[num_commands++] = (struct command) {
       .name = "set_light_brightness",
       .function = set_light_brightness
    };

    commands[num_commands++] = (struct command) {
       .name = "turn_on_fan",
       .function = turn_on_fan
    };

    commands[num_commands++] = (struct command) {
       .name = "turn_off_fan",
       .function = turn_off_fan
    };

    commands[num_commands++] = (struct command) {
       .name = "set_fan_speed",
       .function = set_fan_speed
    };

    char input[100];
    while (fgets(input, sizeof(input), stdin)!= NULL) {
        char *token = strtok(input, " ");
        if (token == NULL)
            continue;

        for (int i = 0; i < num_commands; i++) {
            if (strcmp(token, commands[i].name) == 0) {
                commands[i].function();
                break;
            }
        }
    }

    return 0;
}