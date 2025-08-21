//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of lights
#define MAX_LIGHTS 10

typedef struct {
    char name[20];
    int status;
    int brightness;
} Light;

// Initialize all lights to be off and at minimum brightness
void initLights(Light lights[MAX_LIGHTS]) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        strcpy(lights[i].name, "Light ");
        lights[i].status = 0;
        lights[i].brightness = 0;
    }
}

// Print the status of all lights
void printLights(Light lights[MAX_LIGHTS]) {
    printf("Light Status Brightness\n");
    for (int i = 0; i < MAX_LIGHTS; i++) {
        printf("%-20s %d %d\n", lights[i].name, lights[i].status, lights[i].brightness);
    }
}

// Turn a light on or off
void toggleLight(Light *light) {
    if (light->status == 0) {
        light->status = 1;
    } else {
        light->status = 0;
    }
}

// Increase or decrease the brightness of a light
void adjustBrightness(Light *light, int delta) {
    if (delta > 0 && light->brightness < 100) {
        light->brightness += delta;
    } else if (delta < 0 && light->brightness > 0) {
        light->brightness -= delta;
    }
}

// Parse a command string and execute the appropriate action
void executeCommand(char *command, Light lights[MAX_LIGHTS]) {
    char lightName[20];
    int lightIndex = -1;
    int delta = 0;

    // Extract the light name and index from the command
    sscanf(command, "%s %d", lightName, &delta);

    // Search for the light with the given name
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (strcmp(lightName, lights[i].name) == 0) {
            lightIndex = i;
            break;
        }
    }

    // Execute the appropriate action based on the command
    if (strcmp(command, "on") == 0) {
        toggleLight(&lights[lightIndex]);
    } else if (strcmp(command, "off") == 0) {
        toggleLight(&lights[lightIndex]);
    } else if (strcmp(command, "up") == 0 || strcmp(command, "down") == 0) {
        adjustBrightness(&lights[lightIndex], delta);
    }
}

// Main program loop
int main() {
    Light lights[MAX_LIGHTS];
    initLights(lights);

    while (1) {
        printf("Enter a command (light on/off/up/down): ");
        scanf("%s", lights[MAX_LIGHTS - 1].name);
        executeCommand(lights[MAX_LIGHTS - 1].name, lights);
        printLights(lights);
    }

    return 0;
}