//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIGHTS 10
#define NAME_LENGTH 20

typedef struct {
    char name[NAME_LENGTH];
    int is_on;
} SmartLight;

SmartLight lights[MAX_LIGHTS];
int light_count = 0;

// Function to add a new smart light
void add_light(const char* name) {
    if (light_count >= MAX_LIGHTS) {
        printf("Maximum number of lights reached.\n");
        return;
    }
    strncpy(lights[light_count].name, name, NAME_LENGTH);
    lights[light_count].is_on = 0; // Turned off by default
    light_count++;
    printf("Light '%s' added.\n", name);
}

// Function to toggle the state of a light
void toggle_light(const char* name) {
    for (int i = 0; i < light_count; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].is_on = !lights[i].is_on;
            printf("Light '%s' is now %s.\n", lights[i].name, lights[i].is_on ? "ON" : "OFF");
            return;
        }
    }
    printf("Light '%s' not found.\n", name);
}

// Function to list all lights and their states
void list_lights() {
    if (light_count == 0) {
        printf("No lights available.\n");
        return;
    }

    printf("Available Smart Lights:\n");
    for (int i = 0; i < light_count; i++) {
        printf(" - %s: %s\n", lights[i].name, lights[i].is_on ? "ON" : "OFF");
    }
}

// Function to turn on all lights
void turn_on_all_lights() {
    for (int i = 0; i < light_count; i++) {
        lights[i].is_on = 1;
    }
    printf("All lights are now ON.\n");
}

// Function to turn off all lights
void turn_off_all_lights() {
    for (int i = 0; i < light_count; i++) {
        lights[i].is_on = 0;
    }
    printf("All lights are now OFF.\n");
}

// Function to execute user commands
void execute_command(const char* command, const char* light_name) {
    if (strcmp(command, "ADD") == 0) {
        add_light(light_name);
    } else if (strcmp(command, "TOGGLE") == 0) {
        toggle_light(light_name);
    } else if (strcmp(command, "LIST") == 0) {
        list_lights();
    } else if (strcmp(command, "ON_ALL") == 0) {
        turn_on_all_lights();
    } else if (strcmp(command, "OFF_ALL") == 0) {
        turn_off_all_lights();
    } else {
        printf("Unknown command: %s\n", command);
    }
}

// Main function for command-line interface
int main() {
    char command[20];
    char light_name[NAME_LENGTH];

    printf("Welcome to the Smart Home Light Control System!\n");
    printf("Available commands: ADD <name>, TOGGLE <name>, LIST, ON_ALL, OFF_ALL, EXIT\n");

    while (1) {
        printf("Enter command: ");
        scanf(" %19s", command);

        if (strcmp(command, "EXIT") == 0) {
            break;
        }

        if (strcmp(command, "ADD") == 0 || strcmp(command, "TOGGLE") == 0) {
            scanf(" %19s", light_name);
            execute_command(command, light_name);
        } else {
            execute_command(command, NULL);
        }
    }

    printf("Exiting Smart Home Light Control System. Goodbye!\n");
    return 0;
}