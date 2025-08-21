//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIGHTS 5
#define COMMAND_BUFFER_SIZE 256

typedef enum {
    OFF,
    ON
} LightState;

typedef struct {
    char name[20];
    LightState state;
} Light;

Light lights[MAX_LIGHTS];
int light_count = 0;

void add_light(const char* name) {
    if (light_count < MAX_LIGHTS) {
        strcpy(lights[light_count].name, name);
        lights[light_count].state = OFF;
        light_count++;
        printf("Light '%s' added.\n", name);
    } else {
        printf("Max light limit reached.\n");
    }
}

void toggle_light(const char* name) {
    for (int i = 0; i < light_count; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].state = (lights[i].state == OFF) ? ON : OFF;
            printf("Light '%s' is now %s.\n", lights[i].name, lights[i].state == ON ? "ON" : "OFF");
            return;
        }
    }
    printf("Light '%s' not found.\n", name);
}

void show_lights() {
    printf("Current light states:\n");
    for (int i = 0; i < light_count; i++) {
        printf(" - %s: %s\n", lights[i].name, lights[i].state == ON ? "ON" : "OFF");
    }
}

void execute_command(const char* command) {
    char action[10];
    char name[20];

    if (sscanf(command, "add %19s", name) == 1) {
        add_light(name);
    } else if (sscanf(command, "toggle %19s", name) == 1) {
        toggle_light(name);
    } else if (strcmp(command, "show") == 0) {
        show_lights();
    } else {
        printf("Unknown command: '%s'\n", command);
    }
}

int main() {
    char command[COMMAND_BUFFER_SIZE];

    printf("Welcome to the Smart Light Control System.\n");
    printf("Available commands: add <name>, toggle <name>, show, exit\n");

    while (1) {
        printf("Enter command: ");
        if (fgets(command, COMMAND_BUFFER_SIZE, stdin) != NULL) {
            command[strcspn(command, "\n")] = 0; // Remove newline character
            if (strcmp(command, "exit") == 0) {
                printf("Exiting Smart Light Control System.\n");
                break;
            }
            execute_command(command);
        } else {
            printf("Error reading command.\n");
        }
    }

    return 0;
}