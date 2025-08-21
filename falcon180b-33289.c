//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIGHTS 10

// Define the structure for a light
typedef struct {
    char name[20];
    int status; // 0 = off, 1 = on
} Light;

// Function to turn a light on/off
void toggleLight(Light lights[], int numLights, char* lightName) {
    int i;
    for (i = 0; i < numLights; i++) {
        if (strcmp(lights[i].name, lightName) == 0) {
            lights[i].status = (lights[i].status + 1) % 2;
            printf("%s is now %s\n", lights[i].name, (lights[i].status == 0)? "off" : "on");
            break;
        }
    }
}

// Function to turn all lights on/off
void toggleAllLights(Light lights[], int numLights) {
    int i;
    for (i = 0; i < numLights; i++) {
        lights[i].status = (lights[i].status + 1) % 2;
        printf("%s is now %s\n", lights[i].name, (lights[i].status == 0)? "off" : "on");
    }
}

int main() {
    // Initialize the lights
    Light lights[MAX_LIGHTS];
    int numLights = 0;
    char lightName[20];

    // Add some lights
    strcpy(lights[numLights].name, "Living Room");
    lights[numLights].status = 0;
    numLights++;

    strcpy(lights[numLights].name, "Kitchen");
    lights[numLights].status = 1;
    numLights++;

    strcpy(lights[numLights].name, "Bedroom");
    lights[numLights].status = 0;
    numLights++;

    // Print the initial light status
    printf("Initial light status:\n");
    for (int i = 0; i < numLights; i++) {
        printf("%s: %s\n", lights[i].name, (lights[i].status == 0)? "off" : "on");
    }

    // Turn on/off some lights
    toggleLight(lights, numLights, "Living Room");
    toggleLight(lights, numLights, "Kitchen");
    toggleAllLights(lights, numLights);

    // Print the final light status
    printf("\nFinal light status:\n");
    for (int i = 0; i < numLights; i++) {
        printf("%s: %s\n", lights[i].name, (lights[i].status == 0)? "off" : "on");
    }

    return 0;
}