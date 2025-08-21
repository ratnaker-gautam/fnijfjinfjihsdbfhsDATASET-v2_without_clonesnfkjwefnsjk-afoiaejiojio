//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Define the maximum number of lights
#define MAX_LIGHTS 10

// Define the structure for each light
typedef struct {
    char name[20];
    bool isOn;
    int brightness;
} Light;

// Function to initialize a light
void initLight(Light* light, char* name, bool isOn, int brightness) {
    strcpy(light->name, name);
    light->isOn = isOn;
    light->brightness = brightness;
}

// Function to turn a light on
void turnOnLight(Light* light) {
    light->isOn = true;
    printf("Light %s turned on.\n", light->name);
}

// Function to turn a light off
void turnOffLight(Light* light) {
    light->isOn = false;
    printf("Light %s turned off.\n", light->name);
}

// Function to change the brightness of a light
void changeBrightness(Light* light, int brightness) {
    light->brightness = brightness;
    printf("Light %s brightness changed to %d.\n", light->name, light->brightness);
}

// Function to print the status of all lights
void printLights(Light lights[], int numLights) {
    printf("=== Light Status ===\n");
    for (int i = 0; i < numLights; i++) {
        printf("Light %d: %s (%s)\n", i+1, lights[i].name, lights[i].isOn? "On" : "Off");
    }
}

int main() {
    // Initialize the lights
    Light lights[MAX_LIGHTS];
    initLight(&lights[0], "Living Room", true, 50);
    initLight(&lights[1], "Bedroom", false, 25);
    initLight(&lights[2], "Kitchen", true, 75);

    // Print the initial status of the lights
    printLights(lights, 3);

    // Turn off the living room light
    turnOffLight(&lights[0]);

    // Change the brightness of the kitchen light
    changeBrightness(&lights[2], 40);

    // Print the updated status of the lights
    printLights(lights, 3);

    return 0;
}