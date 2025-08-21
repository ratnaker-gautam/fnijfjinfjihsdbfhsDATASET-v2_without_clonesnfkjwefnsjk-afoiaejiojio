//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMANDS 100
#define MAX_COMMAND_LENGTH 100

typedef struct {
    char *command;
    void (*function)(char *arguments);
} command_t;

void turn_on_light(char *arguments) {
    printf("Turning on light...\n");
}

void turn_off_light(char *arguments) {
    printf("Turning off light...\n");
}

void set_temperature(char *arguments) {
    printf("Setting temperature...\n");
}

void play_music(char *arguments) {
    printf("Playing music...\n");
}

int main() {
    int num_commands = 0;
    command_t commands[MAX_COMMANDS];

    commands[num_commands].command = "turn_on_light";
    commands[num_commands].function = turn_on_light;
    num_commands++;

    commands[num_commands].command = "turn_off_light";
    commands[num_commands].function = turn_off_light;
    num_commands++;

    commands[num_commands].command = "set_temperature";
    commands[num_commands].function = set_temperature;
    num_commands++;

    commands[num_commands].command = "play_music";
    commands[num_commands].function = play_music;
    num_commands++;

    char input_buffer[MAX_COMMAND_LENGTH];
    while (1) {
        printf("Enter command: ");
        fgets(input_buffer, MAX_COMMAND_LENGTH, stdin);
        input_buffer[strcspn(input_buffer, "\n")] = '\0';

        for (int i = 0; i < num_commands; i++) {
            if (strcmp(input_buffer, commands[i].command) == 0) {
                commands[i].function(input_buffer + strlen(commands[i].command) + 1);
                break;
            }
        }
    }

    return 0;
}