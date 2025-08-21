//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define the number of lights in the smart home
#define NUM_LIGHTS 5

// Define the maximum brightness level for each light
#define MAX_BRIGHTNESS 100

// Define the structure for each light
typedef struct {
    char name[20];
    int brightness;
} Light;

// Define the array of lights
Light lights[NUM_LIGHTS];

// Define the function prototypes
void initLights();
void setLight(int index, char* name, int brightness);
void turnOnLight(int index);
void turnOffLight(int index);
void setLightBrightness(int index, int brightness);
void printLightStatus(int index);

int main() {
    // Initialize the lights
    initLights();

    // Turn on the lights
    for (int i = 0; i < NUM_LIGHTS; i++) {
        turnOnLight(i);
    }

    // Set the brightness of each light
    setLightBrightness(0, 75);
    setLightBrightness(1, 50);
    setLightBrightness(2, 25);
    setLightBrightness(3, 75);
    setLightBrightness(4, 50);

    // Print the status of each light
    for (int i = 0; i < NUM_LIGHTS; i++) {
        printLightStatus(i);
    }

    // Turn off the lights
    for (int i = 0; i < NUM_LIGHTS; i++) {
        turnOffLight(i);
    }

    return 0;
}

// Initialize the lights
void initLights() {
    for (int i = 0; i < NUM_LIGHTS; i++) {
        lights[i].brightness = 0;
    }
}

// Set the name and brightness of a light
void setLight(int index, char* name, int brightness) {
    strcpy(lights[index].name, name);
    lights[index].brightness = brightness;
}

// Turn on a light
void turnOnLight(int index) {
    lights[index].brightness = MAX_BRIGHTNESS;
}

// Turn off a light
void turnOffLight(int index) {
    lights[index].brightness = 0;
}

// Set the brightness of a light
void setLightBrightness(int index, int brightness) {
    lights[index].brightness = brightness;
}

// Print the status of a light
void printLightStatus(int index) {
    printf("Light %s: %d%%\n", lights[index].name, lights[index].brightness);
}