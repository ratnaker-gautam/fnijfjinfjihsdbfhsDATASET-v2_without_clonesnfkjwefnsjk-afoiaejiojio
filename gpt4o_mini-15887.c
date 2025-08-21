//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

typedef enum {
    RED,
    GREEN,
    YELLOW
} TrafficLightState;

typedef struct {
    TrafficLightState state;
    int duration; // Duration for each light in seconds
} TrafficLight;

void display_light(TrafficLight light) {
    switch (light.state) {
        case RED:
            printf("\033[0;31m"); // Red color
            printf("Red Light ON! Please STOP.\n");
            break;
        case GREEN:
            printf("\033[0;32m"); // Green color
            printf("Green Light ON! You may GO.\n");
            break;
        case YELLOW:
            printf("\033[0;33m"); // Yellow color
            printf("Yellow Light ON! Get READY to STOP.\n");
            break;
    }
    printf("\033[0m"); // Reset color
}

void change_light(TrafficLight *light) {
    switch (light->state) {
        case RED:
            light->state = GREEN;
            light->duration = 60; // Duration in seconds
            break;
        case GREEN:
            light->state = YELLOW;
            light->duration = 5; // Duration in seconds
            break;
        case YELLOW:
            light->state = RED;
            light->duration = 60; // Duration in seconds
            break;
        default:
            printf("Error: Invalid Traffic Light State.\n");
            exit(EXIT_FAILURE);
    }
}

int main() {
    TrafficLight light = {RED, 60}; // Initialize the traffic light to RED with 60 seconds duration

    // Infinite loop to run the traffic light controller
    while (1) {
        display_light(light);
        sleep(light.duration); // Wait for the duration of the current light
        change_light(&light);  // Transition to the next light
    }

    return 0;
}