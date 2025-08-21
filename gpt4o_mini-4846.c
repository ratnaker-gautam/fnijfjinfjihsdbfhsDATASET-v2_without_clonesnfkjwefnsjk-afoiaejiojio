//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: standalone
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
} TrafficLight;

void changeLight(TrafficLight *light) {
    switch (light->state) {
        case RED:
            light->state = GREEN;
            printf("Light changed to GREEN\n");
            sleep(5); // Green for 5 seconds
            break;
        case GREEN:
            light->state = YELLOW;
            printf("Light changed to YELLOW\n");
            sleep(2); // Yellow for 2 seconds
            break;
        case YELLOW:
            light->state = RED;
            printf("Light changed to RED\n");
            sleep(5); // Red for 5 seconds
            break;
        default:
            light->state = OFF;
            printf("Light is OFF\n");
            break;
    }
}

void displayState(TrafficLightState state) {
    switch (state) {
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
        default:
            printf("UNKNOWN STATE\n");
            break;
    }
}

void runTrafficLight(TrafficLight *light) {
    while (light->state != OFF) {
        displayState(light->state);
        changeLight(light);
    }
}

TrafficLight* createTrafficLight() {
    TrafficLight *newLight = (TrafficLight *)malloc(sizeof(TrafficLight));
    if (newLight == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(1);
    }
    newLight->state = RED; // Initial state is RED
    return newLight;
}

void destroyTrafficLight(TrafficLight *light) {
    free(light);
}

int main() {
    TrafficLight *trafficLight = createTrafficLight();
    
    printf("Traffic Light Simulation Starting...\n");
    runTrafficLight(trafficLight);

    // Simulating a condition to turn the light OFF after some time
    printf("Turning OFF traffic light after the simulation.\n");
    trafficLight->state = OFF;
    displayState(trafficLight->state);
    
    destroyTrafficLight(trafficLight);
    
    return 0;
}