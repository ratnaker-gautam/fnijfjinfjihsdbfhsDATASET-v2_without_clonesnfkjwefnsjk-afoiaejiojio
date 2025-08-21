//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMANDS 100

struct command {
    char *name;
    void (*func)(void);
};

void turn_on_lights(void) {
    printf("Turning on the lights!\n");
}

void turn_off_lights(void) {
    printf("Turning off the lights!\n");
}

void set_temperature(int temp) {
    printf("Setting temperature to %d degrees!\n", temp);
}

void play_music(void) {
    printf("Playing music!\n");
}

int main(void) {
    struct command commands[MAX_COMMANDS] = {{"turn_on_lights", turn_on_lights},
                                              {"turn_off_lights", turn_off_lights},
                                              {"set_temperature", set_temperature},
                                              {"play_music", play_music}};

    int num_commands = sizeof(commands) / sizeof(commands[0]);

    char input[256];
    while (1) {
        printf("Enter a command: ");
        fgets(input, sizeof(input), stdin);

        char *command = strtok(input, " ");
        if (command == NULL) {
            continue;
        }

        for (int i = 0; i < num_commands; i++) {
            if (strcmp(command, commands[i].name) == 0) {
                commands[i].func();
                break;
            }
        }
    }

    return 0;
}