//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

typedef enum {
    RED,
    YELLOW,
    GREEN
} TrafficLightColor;

typedef struct {
    TrafficLightColor color;
    int duration; // Duration for which the light remains in this color
} TrafficLight;

void initializeLight(TrafficLight *light, TrafficLightColor color, int duration) {
    light->color = color;
    light->duration = duration;
}

void displayLight(TrafficLight *light) {
    switch (light->color) {
        case RED:
            printf("Traffic Light is RED (Duration: %d seconds)\n", light->duration);
            break;
        case YELLOW:
            printf("Traffic Light is YELLOW (Duration: %d seconds)\n", light->duration);
            break;
        case GREEN:
            printf("Traffic Light is GREEN (Duration: %d seconds)\n", light->duration);
            break;
    }
}

void waitForDuration(int duration) {
    sleep(duration);
}

void cycleTrafficLights(TrafficLight *lights, int lightCount) {
    for (int i = 0; i < lightCount; i++) {
        displayLight(&lights[i]);
        waitForDuration(lights[i].duration);
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator

    // Create traffic lights with random durations
    TrafficLight lights[3];
    initializeLight(&lights[0], RED, rand() % 6 + 5);    // RED for 5-10 seconds
    initializeLight(&lights[1], YELLOW, rand() % 3 + 2); // YELLOW for 2-4 seconds
    initializeLight(&lights[2], GREEN, rand() % 6 + 5);   // GREEN for 5-10 seconds

    while (1) {
        printf("\nCycle of Traffic Lights:\n");
        cycleTrafficLights(lights, 3);

        // Randomly change the durations for the next cycle
        initializeLight(&lights[0], RED, rand() % 6 + 5);    
        initializeLight(&lights[1], YELLOW, rand() % 3 + 2);
        initializeLight(&lights[2], GREEN, rand() % 6 + 5);
    }

    return 0; // This will never be reached
}