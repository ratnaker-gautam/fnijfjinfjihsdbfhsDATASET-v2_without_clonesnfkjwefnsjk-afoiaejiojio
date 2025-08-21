//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LIGHTS 10

// Struct to hold light information
typedef struct {
    char name[50];
    bool isOn;
} Light;

// Function to initialize a light
void initLight(Light* light, char* name) {
    strcpy(light->name, name);
    light->isOn = false;
}

// Function to turn a light on
void turnOnLight(Light* light) {
    light->isOn = true;
}

// Function to turn a light off
void turnOffLight(Light* light) {
    light->isOn = false;
}

// Function to toggle a light
void toggleLight(Light* light) {
    if (light->isOn) {
        turnOffLight(light);
    } else {
        turnOnLight(light);
    }
}

// Function to print light status
void printLightStatus(Light* light) {
    if (light->isOn) {
        printf("%s is on\n", light->name);
    } else {
        printf("%s is off\n", light->name);
    }
}

int main() {
    // Initialize lights
    Light lights[MAX_LIGHTS];
    initLight(&lights[0], "Living Room");
    initLight(&lights[1], "Bedroom");
    initLight(&lights[2], "Kitchen");

    // Turn on lights
    turnOnLight(&lights[0]);
    turnOnLight(&lights[2]);

    // Print light status
    printLightStatus(&lights[0]);
    printLightStatus(&lights[1]);
    printLightStatus(&lights[2]);

    // Toggle lights
    toggleLight(&lights[0]);
    toggleLight(&lights[2]);

    // Print light status
    printLightStatus(&lights[0]);
    printLightStatus(&lights[1]);
    printLightStatus(&lights[2]);

    return 0;
}