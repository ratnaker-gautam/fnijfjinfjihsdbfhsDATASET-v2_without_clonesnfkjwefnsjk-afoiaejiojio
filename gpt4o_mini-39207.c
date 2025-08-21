//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: systematic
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
    int duration;  // Duration in seconds
} TrafficLight;

void initTrafficLight(TrafficLight *light, TrafficLightState initialState, int duration) {
    light->state = initialState;
    light->duration = duration;
}

void displayTrafficLight(TrafficLight *light) {
    switch (light->state) {
        case RED:
            printf("\nTraffic Light: RED\n");
            printf("Please STOP!\n");
            break;
        case GREEN:
            printf("\nTraffic Light: GREEN\n");
            printf("You can GO!\n");
            break;
        case YELLOW:
            printf("\nTraffic Light: YELLOW\n");
            printf("Please prepare to STOP!\n");
            break;
    }
    printf("Duration: %d seconds\n", light->duration);
}

void changeTrafficLight(TrafficLight *light) {
    switch (light->state) {
        case RED:
            light->state = GREEN;
            light->duration = 10; // Green for 10 seconds
            break;
        case GREEN:
            light->state = YELLOW;
            light->duration = 3; // Yellow for 3 seconds
            break;
        case YELLOW:
            light->state = RED;
            light->duration = 7; // Red for 7 seconds
            break;
    }
}

void trafficLightController() {
    TrafficLight light;
    initTrafficLight(&light, RED, 7);

    while (1) {
        displayTrafficLight(&light);
        sleep(light.duration);
        changeTrafficLight(&light);
    }
}

int main() {
    printf("Traffic Light Controller Simulation\n");
    printf("Press Ctrl+C to stop the program.\n\n");
    trafficLightController();

    return 0; // This line will never actually be reached
}