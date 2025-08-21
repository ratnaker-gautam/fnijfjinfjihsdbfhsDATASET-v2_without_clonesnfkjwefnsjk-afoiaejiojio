//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

typedef enum {
    RED,
    YELLOW,
    GREEN
} TrafficLightState;

typedef struct {
    TrafficLightState state;
    int duration; // duration in seconds
} TrafficLight;

void displayLightState(TrafficLight light) {
    switch (light.state) {
        case RED:
            printf("\033[31;1mRED\033[0m\n"); // Bright red
            break;
        case YELLOW:
            printf("\033[33;1mYELLOW\033[0m\n"); // Bright yellow
            break;
        case GREEN:
            printf("\033[32;1mGREEN\033[0m\n"); // Bright green
            break;
    }
}

void changeLightState(TrafficLight *light) {
    switch (light->state) {
        case RED:
            light->state = GREEN;
            light->duration = 30; // Green for 30 seconds
            break;
        case GREEN:
            light->state = YELLOW;
            light->duration = 5; // Yellow for 5 seconds
            break;
        case YELLOW:
            light->state = RED;
            light->duration = 30; // Red for 30 seconds
            break;
    }
}

void runTrafficLight(TrafficLight *light) {
    while (1) {
        displayLightState(*light);
        sleep(light->duration);
        changeLightState(light);
    }
}

int main() {
    TrafficLight light = {RED, 30}; // Starts with RED light

    printf("Starting Traffic Light Controller...\n");
    runTrafficLight(&light);

    return 0;
}