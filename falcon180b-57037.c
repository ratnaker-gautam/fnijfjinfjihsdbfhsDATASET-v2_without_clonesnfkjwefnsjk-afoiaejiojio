//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMAND_LENGTH 100
#define MAX_NUM_LIGHTS 10

typedef struct {
    char name[MAX_COMMAND_LENGTH];
    int light_index;
} LightCommand;

int num_lights = 0;
LightCommand light_commands[MAX_NUM_LIGHTS];

void add_light(char* name) {
    if (num_lights >= MAX_NUM_LIGHTS) {
        printf("Maximum number of lights reached.\n");
        return;
    }
    strcpy(light_commands[num_lights].name, name);
    light_commands[num_lights].light_index = num_lights;
    num_lights++;
}

void process_command(char* command) {
    char* token = strtok(command, " ");
    if (token == NULL) {
        printf("Invalid command.\n");
        return;
    }
    if (strcmp(token, "on") == 0 || strcmp(token, "off") == 0) {
        if (num_lights == 0) {
            printf("No lights added.\n");
            return;
        }
        int light_index = -1;
        for (int i = 0; i < num_lights; i++) {
            if (strcmp(light_commands[i].name, token) == 0) {
                light_index = i;
                break;
            }
        }
        if (light_index == -1) {
            printf("Light not found.\n");
            return;
        }
        if (strcmp(token, "on") == 0) {
            printf("Turning on light %s.\n", light_commands[light_index].name);
        } else {
            printf("Turning off light %s.\n", light_commands[light_index].name);
        }
    } else {
        printf("Invalid command.\n");
    }
}

int main() {
    add_light("living room");
    add_light("kitchen");
    add_light("bedroom");
    while (1) {
        char command[MAX_COMMAND_LENGTH];
        printf("Enter command: ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        process_command(command);
    }
    return 0;
}