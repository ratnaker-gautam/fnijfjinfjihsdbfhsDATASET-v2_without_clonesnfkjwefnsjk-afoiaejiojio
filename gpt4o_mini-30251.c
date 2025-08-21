//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

typedef enum {
    RED,
    GREEN,
    YELLOW,
    OFF
} TrafficLightState;

typedef struct {
    TrafficLightState state;
    int duration; // Duration in seconds for each light
} TrafficLight;

void changeState(TrafficLight *light, TrafficLightState newState, int duration) {
    light->state = newState;
    light->duration = duration;

    printf("Traffic Light State: ");
    switch (light->state) {
        case RED:
            printf("RED\n");
            break;
        case GREEN:
            printf("GREEN\n");
            break;
        case YELLOW:
            printf("YELLOW\n");
            break;
        case OFF:
            printf("OFF\n");
            break;
    }
    sleep(light->duration);
}

void runTrafficLight(TrafficLight *light) {
    while (1) {
        changeState(light, GREEN, 30); // Green for 30 seconds
        changeState(light, YELLOW, 5); // Yellow for 5 seconds
        changeState(light, RED, 30);    // Red for 30 seconds
    }
}

int main() {
    printf("Starting Traffic Light Controller...\n");

    TrafficLight trafficLight;
    trafficLight.state = OFF; // Initial state
    trafficLight.duration = 0;

    changeState(&trafficLight, OFF, 0); // Light starts off

    runTrafficLight(&trafficLight); // Start the traffic light cycle

    return 0; // This line is never reached
}