//Falcon2-11B DATASET v1.0 Category: Traffic Light Controller ; Style: optimized
#include <stdio.h>
#include <stdlib.h>

#define RED 0
#define YELLOW 1
#define GREEN 2

// Structure to hold the state of each light
typedef struct {
    int state;
} Light;

// Function to initialize the traffic lights
void initTrafficLights() {
    Light redLight = {RED};
    Light yellowLight = {YELLOW};
    Light greenLight = {GREEN};
    return;
}

// Function to update the state of a light
void updateLight(Light* light) {
    light->state = (light->state == RED)? GREEN : (light->state == GREEN)? RED : YELLOW;
    return;
}

// Function to print the state of all lights
void printLights() {
    Light redLight = {RED};
    Light yellowLight = {YELLOW};
    Light greenLight = {GREEN};

    printf("Red Light: %d\n", redLight.state);
    printf("Yellow Light: %d\n", yellowLight.state);
    printf("Green Light: %d\n", greenLight.state);
    return;
}

int main() {
    Light redLight = {RED};
    Light yellowLight = {YELLOW};
    Light greenLight = {GREEN};

    initTrafficLights();
    printf("Initial state:\n");
    printLights();

    updateLight(&redLight);
    updateLight(&yellowLight);
    updateLight(&greenLight);

    printf("Final state:\n");
    printLights();

    return 0;
}