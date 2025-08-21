//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LIGHTS 10
#define MAX_LIGHT_NAME_LENGTH 20

// Struct to represent a light
typedef struct {
    char name[MAX_LIGHT_NAME_LENGTH];
    int state;
    int brightness;
} Light;

// Global array of lights
Light lights[MAX_LIGHTS];

// Function prototypes
void initLights();
void turnLightOn(int index);
void turnLightOff(int index);
void setLightBrightness(int index, int brightness);
void printLightStatus(int index);

int main() {
    // Initialize random seed
    srand(time(0));

    // Initialize lights
    initLights();

    // Example usage
    int lightIndex = rand() % MAX_LIGHTS;
    turnLightOn(lightIndex);
    setLightBrightness(lightIndex, rand() % 101);
    printLightStatus(lightIndex);

    return 0;
}

void initLights() {
    int i;
    for (i = 0; i < MAX_LIGHTS; i++) {
        lights[i].state = 0;
        lights[i].brightness = 0;
        strcpy(lights[i].name, "Light ");
        lights[i].name[strlen(lights[i].name)] = '0' + i;
    }
}

void turnLightOn(int index) {
    lights[index].state = 1;
    printf("Turning on light %s\n", lights[index].name);
}

void turnLightOff(int index) {
    lights[index].state = 0;
    printf("Turning off light %s\n", lights[index].name);
}

void setLightBrightness(int index, int brightness) {
    lights[index].brightness = brightness;
    printf("Setting brightness of light %s to %d\n", lights[index].name, brightness);
}

void printLightStatus(int index) {
    if (lights[index].state == 0) {
        printf("Light %s is off\n", lights[index].name);
    } else {
        printf("Light %s is on with brightness %d\n", lights[index].name, lights[index].brightness);
    }
}