//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of lights
#define MAX_LIGHTS 10

// Define the light states
#define OFF 0
#define ON 1

// Define the light commands
#define TURN_ON "on"
#define TURN_OFF "off"

// Create a struct to represent a light
typedef struct {
    int id;
    char *name;
    int state;
} light;

// Create an array of lights
light lights[MAX_LIGHTS];

// Initialize the lights
void init_lights() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        lights[i].id = i;
        lights[i].name = NULL;
        lights[i].state = OFF;
    }
}

// Find a light by its ID
light *find_light_by_id(int id) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (lights[i].id == id) {
            return &lights[i];
        }
    }
    return NULL;
}

// Find a light by its name
light *find_light_by_name(char *name) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            return &lights[i];
        }
    }
    return NULL;
}

// Turn on a light
void turn_on_light(light *light) {
    light->state = ON;
}

// Turn off a light
void turn_off_light(light *light) {
    light->state = OFF;
}

// Parse a command
int parse_command(char *command) {
    char *argv[3];
    int argc = 0;

    // Tokenize the command
    char *token = strtok(command, " ");
    while (token != NULL) {
        argv[argc++] = token;
        token = strtok(NULL, " ");
    }

    // Check the command
    if (argc < 2) {
        return -1;
    }

    if (strcmp(argv[0], TURN_ON) == 0) {
        // Turn on the light
        light *light = find_light_by_name(argv[1]);
        if (light != NULL) {
            turn_on_light(light);
            return 0;
        } else {
            return -1;
        }
    } else if (strcmp(argv[0], TURN_OFF) == 0) {
        // Turn off the light
        light *light = find_light_by_name(argv[1]);
        if (light != NULL) {
            turn_off_light(light);
            return 0;
        } else {
            return -1;
        }
    } else {
        // Invalid command
        return -1;
    }
}

// Main function
int main() {
    // Initialize the lights
    init_lights();

    // Get the command from the user
    char command[100];
    printf("Enter a command: ");
    fgets(command, 100, stdin);

    // Parse the command
    int result = parse_command(command);

    // Print the result
    if (result == 0) {
        printf("Command successful.\n");
    } else {
        printf("Invalid command.\n");
    }

    return 0;
}