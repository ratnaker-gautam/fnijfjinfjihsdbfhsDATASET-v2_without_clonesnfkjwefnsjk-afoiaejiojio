//Falcon2-11B DATASET v1.0 Category: Smart home automation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>

#define NUM_ROOMS 3
#define NUM_LIGHTS_PER_ROOM 2

// Define the state of each light in each room
typedef enum {
    OFF,
    ON
} LightState;

// Structure to hold the state of all lights
typedef struct {
    LightState state[NUM_ROOMS][NUM_LIGHTS_PER_ROOM];
} LightStateArray;

// Function to set the state of a specific light
void setLightState(LightStateArray *lights, int room, int light, LightState state) {
    lights->state[room][light] = state;
}

// Function to get the state of a specific light
LightState getLightState(LightStateArray *lights, int room, int light) {
    return lights->state[room][light];
}

// Function to turn all lights on or off
void toggleAllLights(LightStateArray *lights) {
    for (int i = 0; i < NUM_ROOMS; i++) {
        for (int j = 0; j < NUM_LIGHTS_PER_ROOM; j++) {
            lights->state[i][j] = (lights->state[i][j] == ON)? OFF : ON;
        }
    }
}

int main() {
    // Create an array to hold the state of all lights
    LightStateArray lights;

    // Set the initial state of all lights
    setLightState(&lights, 0, 0, ON);
    setLightState(&lights, 0, 1, OFF);
    setLightState(&lights, 1, 0, ON);
    setLightState(&lights, 1, 1, OFF);
    setLightState(&lights, 2, 0, ON);
    setLightState(&lights, 2, 1, OFF);

    // Print the initial state of all lights
    printf("Initial state of all lights:\n");
    for (int i = 0; i < NUM_ROOMS; i++) {
        for (int j = 0; j < NUM_LIGHTS_PER_ROOM; j++) {
            printf("%d ", getLightState(&lights, i, j) == ON? 1 : 0);
        }
        printf("\n");
    }

    // Toggle all lights
    toggleAllLights(&lights);

    // Print the new state of all lights
    printf("New state of all lights:\n");
    for (int i = 0; i < NUM_ROOMS; i++) {
        for (int j = 0; j < NUM_LIGHTS_PER_ROOM; j++) {
            printf("%d ", getLightState(&lights, i, j) == ON? 1 : 0);
        }
        printf("\n");
    }

    return 0;
}