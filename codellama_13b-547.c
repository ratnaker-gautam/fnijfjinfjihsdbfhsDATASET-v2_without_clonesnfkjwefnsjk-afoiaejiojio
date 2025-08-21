//Code Llama-13B DATASET v1.0 Category: Smart home light control ; Style: excited
// Smart home light control example program
// This program allows you to control the lights in your home using a smartphone app

// Include necessary headers
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Define constants
#define MAX_LIGHTS 10
#define MAX_COMMANDS 10

// Define structure for light control
typedef struct {
    int id;
    char* name;
    bool on;
    int brightness;
} Light;

// Define structure for light control commands
typedef struct {
    int id;
    char* command;
} Command;

// Define array of lights and commands
Light lights[MAX_LIGHTS];
Command commands[MAX_COMMANDS];

// Define function to turn lights on and off
void turnLightOn(int id) {
    lights[id].on = true;
}

void turnLightOff(int id) {
    lights[id].on = false;
}

// Define function to change brightness of lights
void changeBrightness(int id, int brightness) {
    lights[id].brightness = brightness;
}

// Define function to process commands
void processCommands() {
    for (int i = 0; i < MAX_COMMANDS; i++) {
        Command command = commands[i];
        if (strcmp(command.command, "turn on") == 0) {
            turnLightOn(command.id);
        } else if (strcmp(command.command, "turn off") == 0) {
            turnLightOff(command.id);
        } else if (strcmp(command.command, "brighten") == 0) {
            changeBrightness(command.id, 10);
        } else if (strcmp(command.command, "dim") == 0) {
            changeBrightness(command.id, 0);
        }
    }
}

// Define function to print lights
void printLights() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        Light light = lights[i];
        printf("%d: %s (%s, brightness: %d)\n", light.id, light.name, light.on ? "on" : "off", light.brightness);
    }
}

// Define function to print commands
void printCommands() {
    for (int i = 0; i < MAX_COMMANDS; i++) {
        Command command = commands[i];
        printf("%d: %s\n", command.id, command.command);
    }
}

// Define main function
int main() {
    // Initialize lights and commands
    for (int i = 0; i < MAX_LIGHTS; i++) {
        lights[i].id = i;
        lights[i].name = "Light";
        lights[i].on = false;
        lights[i].brightness = 0;
    }
    for (int i = 0; i < MAX_COMMANDS; i++) {
        commands[i].id = i;
        commands[i].command = "none";
    }

    // Print lights and commands
    printLights();
    printCommands();

    // Process commands
    processCommands();

    // Print lights and commands again
    printLights();
    printCommands();

    return 0;
}