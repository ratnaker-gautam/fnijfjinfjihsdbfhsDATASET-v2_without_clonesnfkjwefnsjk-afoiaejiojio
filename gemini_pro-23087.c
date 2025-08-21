//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: intelligent
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIGHTS 100

// Structure to represent a light
typedef struct {
    bool is_on;
    char *name;
} Light;

// Array of lights
Light lights[MAX_LIGHTS];

// Function to initialize the lights
void initialize_lights() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        lights[i].is_on = false;
        lights[i].name = NULL;
    }
}

// Function to add a light
void add_light(char *name) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (lights[i].name == NULL) {
            lights[i].name = strdup(name);
            break;
        }
    }
}

// Function to turn on a light
void turn_on_light(char *name) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].is_on = true;
            break;
        }
    }
}

// Function to turn off a light
void turn_off_light(char *name) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].is_on = false;
            break;
        }
    }
}

// Function to print the status of the lights
void print_lights() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (lights[i].name != NULL) {
            printf("%s is %s\n", lights[i].name, lights[i].is_on ? "on" : "off");
        }
    }
}

// Main function
int main() {
    initialize_lights();
    add_light("Kitchen");
    add_light("Living Room");
    add_light("Bedroom");
    turn_on_light("Kitchen");
    turn_off_light("Bedroom");
    print_lights();
    return 0;
}