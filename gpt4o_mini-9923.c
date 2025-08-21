//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

typedef enum { RED, GREEN, YELLOW } LightState;

typedef struct {
    LightState northSouth;
    LightState eastWest;
} Intersection;

void initializeTrafficLights(Intersection* intersection) {
    intersection->northSouth = RED;
    intersection->eastWest = RED;
}

void printTrafficLights(Intersection intersection) {
    printf("Traffic Light Status:\n");
    printf("North-South: ");
    switch (intersection.northSouth) {
        case RED:    printf("RED\n"); break;
        case GREEN:  printf("GREEN\n"); break;
        case YELLOW: printf("YELLOW\n"); break;
    }
    
    printf("East-West: ");
    switch (intersection.eastWest) {
        case RED:    printf("RED\n"); break;
        case GREEN:  printf("GREEN\n"); break;
        case YELLOW: printf("YELLOW\n"); break;
    }
    printf("\n");
}

void changeLight(Intersection* intersection) {
    // Handling North-South direction
    if (intersection->northSouth == RED) {
        intersection->northSouth = GREEN;
        intersection->eastWest = RED;
        printTrafficLights(*intersection);
        sleep(5); // Green light duration
    }

    intersection->northSouth = YELLOW;
    printTrafficLights(*intersection);
    sleep(2); // Yellow light duration

    intersection->northSouth = RED;
    printTrafficLights(*intersection);
    // Handle East-West direction
    intersection->eastWest = GREEN;
    printTrafficLights(*intersection);
    sleep(5); // Green light duration for East-West

    intersection->eastWest = YELLOW;
    printTrafficLights(*intersection);
    sleep(2); // Yellow light duration

    intersection->eastWest = RED;
}

int main() {
    Intersection intersection;
    initializeTrafficLights(&intersection);

    printf("Traffic Light Controller Simulation\n");
    printf("Press Ctrl+C to exit.\n\n");
    
    while (1) {
        changeLight(&intersection);
    }

    return 0;
}