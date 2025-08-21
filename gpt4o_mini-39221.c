//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <stdbool.h>

typedef enum {
    RED,
    YELLOW,
    GREEN
} LightState;

typedef struct {
    LightState currentLight;
    unsigned int redDuration;
    unsigned int yellowDuration;
    unsigned int greenDuration;
} TrafficLight;

void signalHandler(int signal) {
    if (signal == SIGINT) {
        printf("\nTraffic Light Controller stopped. Exiting...\n");
        exit(0);
    }
}

void initializeTrafficLight(TrafficLight *light, unsigned int red, unsigned int yellow, unsigned int green) {
    light->currentLight = RED;
    light->redDuration = red;
    light->yellowDuration = yellow;
    light->greenDuration = green;
}

void printLightState(const TrafficLight *light) {
    switch (light->currentLight) {
        case RED:
            printf("Current Light: RED\n");
            break;
        case YELLOW:
            printf("Current Light: YELLOW\n");
            break;
        case GREEN:
            printf("Current Light: GREEN\n");
            break;
        default:
            printf("Unknown State\n");
    }
}

void cycleTrafficLight(TrafficLight *light) {
    while (true) {
        light->currentLight = RED;
        printLightState(light);
        sleep(light->redDuration);
        
        light->currentLight = GREEN;
        printLightState(light);
        sleep(light->greenDuration);
        
        light->currentLight = YELLOW;
        printLightState(light);
        sleep(light->yellowDuration);
    }
}

int main() {
    signal(SIGINT, signalHandler);
    
    TrafficLight trafficLight;
    
    // Configuration: Red for 10 seconds, Green for 15 seconds, Yellow for 5 seconds
    initializeTrafficLight(&trafficLight, 10, 5, 15);

    printf("Starting Traffic Light Controller...\n");

    // Start the traffic light cycling
    cycleTrafficLight(&trafficLight);

    return 0;
}