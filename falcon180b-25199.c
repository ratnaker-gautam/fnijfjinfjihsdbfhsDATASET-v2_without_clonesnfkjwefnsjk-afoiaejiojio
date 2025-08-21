//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMAND_LENGTH 100

typedef struct {
    char* command;
    void (*function)(char*);
} command_t;

void turn_on_light(char* light_name) {
    printf("Turning on light %s\n", light_name);
}

void turn_off_light(char* light_name) {
    printf("Turning off light %s\n", light_name);
}

void set_light_brightness(char* light_name, int brightness) {
    printf("Setting brightness of light %s to %d\n", light_name, brightness);
}

void set_light_color(char* light_name, char* color) {
    printf("Setting color of light %s to %s\n", light_name, color);
}

int main() {
    // Initialize command list
    command_t commands[] = {
        {"turn on", &turn_on_light},
        {"turn off", &turn_off_light},
        {"set brightness", &set_light_brightness},
        {"set color", &set_light_color}
    };

    int num_commands = sizeof(commands) / sizeof(commands[0]);

    char input[MAX_COMMAND_LENGTH];
    while(1) {
        printf("Enter command: ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        char* command = strtok(input, " ");
        if(command == NULL) {
            continue;
        }

        for(int i = 0; i < num_commands; i++) {
            if(strcmp(command, commands[i].command) == 0) {
                char* light_name = strtok(NULL, " ");
                if(light_name == NULL) {
                    printf("Invalid command\n");
                } else {
                    commands[i].function(light_name);
                }
                break;
            }
        }
    }

    return 0;
}