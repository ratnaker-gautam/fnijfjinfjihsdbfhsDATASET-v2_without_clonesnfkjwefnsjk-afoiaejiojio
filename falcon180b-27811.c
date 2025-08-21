//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Define the structure for a light
typedef struct {
    char name[50];
    bool status;
} Light;

// Initialize the lights
void initLights(Light lights[], int numLights) {
    for (int i = 0; i < numLights; i++) {
        lights[i].status = false;
        strcpy(lights[i].name, "Light ");
        int j = 0;
        while (j < i) {
            j++;
            strcat(lights[i].name, " ");
        }
        strcat(lights[i].name, "Off");
    }
}

// Print the status of all lights
void printLights(Light lights[], int numLights) {
    for (int i = 0; i < numLights; i++) {
        printf("%s: %s\n", lights[i].name, lights[i].status? "On" : "Off");
    }
}

// Turn on/off a light
void toggleLight(Light lights[], int numLights, char *name) {
    for (int i = 0; i < numLights; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].status =!lights[i].status;
            printf("%s status changed to %s\n", name, lights[i].status? "On" : "Off");
            return;
        }
    }
    printf("Light %s not found\n", name);
}

// Main function
int main() {
    // Initialize the lights
    Light lights[10];
    initLights(lights, 10);

    // Print the status of all lights
    printLights(lights, 10);

    // Turn on/off lights
    toggleLight(lights, 10, "Light 1");
    toggleLight(lights, 10, "Light 2");
    toggleLight(lights, 10, "Light 3");

    // Print the status of all lights
    printLights(lights, 10);

    return 0;
}