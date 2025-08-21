//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>
#include <signal.h>

#define RED_DURATION 5
#define GREEN_DURATION 5
#define YELLOW_DURATION 2

typedef enum {
    RED,
    GREEN,
    YELLOW
} TrafficLightState;

typedef struct {
    TrafficLightState state;
    int duration;
} TrafficLight;

void displayTrafficLight(TrafficLight light) {
    switch (light.state) {
        case RED:
            printf("Traffic Light is RED\n");
            break;
        case GREEN:
            printf("Traffic Light is GREEN\n");
            break;
        case YELLOW:
            printf("Traffic Light is YELLOW\n");
            break;
    }
}

void *changeTrafficLight(TrafficLight *light) {
    while (true) {
        // RED Light
        light->state = RED;
        light->duration = RED_DURATION;
        displayTrafficLight(*light);
        sleep(light->duration);

        // GREEN Light
        light->state = GREEN;
        light->duration = GREEN_DURATION;
        displayTrafficLight(*light);
        sleep(light->duration);

        // YELLOW Light
        light->state = YELLOW;
        light->duration = YELLOW_DURATION;
        displayTrafficLight(*light);
        sleep(light->duration);
    }
    return NULL;
}

void handleTermination(int signum) {
    printf("\nTraffic Light Controller terminating...\n");
    exit(0);
}

int main() {
    TrafficLight trafficLight;
    trafficLight.state = RED; // Initial state

    struct sigaction sigIntHandler;
    sigIntHandler.sa_handler = handleTermination;
    sigemptyset(&sigIntHandler.sa_mask);
    sigIntHandler.sa_flags = 0;

    if (sigaction(SIGINT, &sigIntHandler, NULL) == -1) {
        perror("Error setting up signal handler");
        exit(EXIT_FAILURE);
    }

    printf("Starting Traffic Light Controller...\n");
    
    changeTrafficLight(&trafficLight);

    return 0;
}