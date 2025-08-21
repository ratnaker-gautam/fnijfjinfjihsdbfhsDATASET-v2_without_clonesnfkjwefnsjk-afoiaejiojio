//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of traffic lights and directions
#define MAX_LIGHTS 10
#define MAX_DIRECTIONS 4

// Define the states of a traffic light
#define RED 0
#define YELLOW 1
#define GREEN 2

// Define the directions of a traffic light
#define NORTH 0
#define EAST 1
#define SOUTH 2
#define WEST 3

typedef struct {
    int state;
    int direction;
} TrafficLight;

// Initialize the traffic lights
void initLights(TrafficLight lights[], int numLights) {
    for (int i = 0; i < numLights; i++) {
        lights[i].state = RED;
        lights[i].direction = NORTH;
    }
}

// Change the state of a traffic light
void changeLight(TrafficLight lights[], int numLights, int lightIndex, int newState) {
    if (lights[lightIndex].state == newState) {
        return;
    }

    lights[lightIndex].state = newState;
    printf("Light %d changed to %s\n", lightIndex + 1, newState == GREEN? "green" : "red");
}

// Change the direction of a traffic light
void changeDirection(TrafficLight lights[], int numLights, int lightIndex, int newDirection) {
    if (lights[lightIndex].direction == newDirection) {
        return;
    }

    lights[lightIndex].direction = newDirection;
    printf("Direction of light %d changed to %s\n", lightIndex + 1, newDirection == NORTH? "north" : newDirection == EAST? "east" : newDirection == SOUTH? "south" : "west");
}

// Simulate the traffic lights
void simulateLights(TrafficLight lights[], int numLights, int simulationTime) {
    srand(time(NULL));

    for (int i = 0; i < simulationTime; i++) {
        for (int j = 0; j < numLights; j++) {
            int random = rand() % 3;

            if (random == 0) {
                changeLight(lights, numLights, j, GREEN);
            } else if (random == 1) {
                changeLight(lights, numLights, j, YELLOW);
            } else {
                changeLight(lights, numLights, j, RED);
            }

            usleep(100000);
        }
    }
}

int main() {
    // Initialize the traffic lights
    TrafficLight lights[MAX_LIGHTS];
    initLights(lights, 5);

    // Simulate the traffic lights for 10 seconds
    simulateLights(lights, 5, 10);

    return 0;
}