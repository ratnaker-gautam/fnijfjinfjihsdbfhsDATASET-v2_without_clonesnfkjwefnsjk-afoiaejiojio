//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define NUM_CARS 10
#define NUM_LIGHTS 5

typedef enum { RED, GREEN, YELLOW } TrafficLightState;

typedef struct {
    int id;
    TrafficLightState state;
    int waitTime;
} TrafficLight;

typedef struct {
    int id;
    int position;
} Car;

// Function prototypes
void initializeLights(TrafficLight lights[], int numLights);
void simulateTraffic(TrafficLight lights[], Car cars[], int numLights, int numCars);
void printTrafficStatus(TrafficLight lights[], Car cars[], int numLights, int numCars);
void changeTrafficLights(TrafficLight lights[], int numLights);
void moveCars(Car cars[], int numCars);

int main() {
    printf("Elementary, my dear Watson! A traffic simulation awaits us.\n");

    TrafficLight lights[NUM_LIGHTS];
    Car cars[NUM_CARS];

    initializeLights(lights, NUM_LIGHTS);
    
    // Initialize car positions
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].id = i + 1;
        cars[i].position = 0; // All cars start at the beginning of the simulation
    }

    // Simulate traffic for a certain duration
    for (int t = 0; t < 15; t++) {
        printf("Minute %d:\n", t + 1);
        simulateTraffic(lights, cars, NUM_LIGHTS, NUM_CARS);
        sleep(1); // Sleep for a second to observe changes
    }

    return 0;
}

void initializeLights(TrafficLight lights[], int numLights) {
    for (int i = 0; i < numLights; i++) {
        lights[i].id = i + 1;
        lights[i].state = (rand() % 3); // Randomize traffic light state
        lights[i].waitTime = 0;
        printf("Traffic Light %d initialized to %s.\n", lights[i].id, 
            lights[i].state == RED ? "RED" :
            lights[i].state == GREEN ? "GREEN" : "YELLOW");
    }
}

void simulateTraffic(TrafficLight lights[], Car cars[], int numLights, int numCars) {
    changeTrafficLights(lights, numLights);
    moveCars(cars, numCars);
    printTrafficStatus(lights, cars, numLights, numCars);
}

void changeTrafficLights(TrafficLight lights[], int numLights) {
    for (int i = 0; i < numLights; i++) {
        if (lights[i].waitTime < 3) {
            lights[i].waitTime++;
        } else {
            lights[i].state = (lights[i].state + 1) % 3; // Cycle through states
            lights[i].waitTime = 0;
            printf("Traffic Light %d changed to %s.\n", lights[i].id, 
                lights[i].state == RED ? "RED" :
                lights[i].state == GREEN ? "GREEN" : "YELLOW");
        }
    }
}

void moveCars(Car cars[], int numCars) {
    for (int i = 0; i < numCars; i++) {
        if (cars[i].position < 20) { // Cars can move until position 20
            cars[i].position++;
            printf("Car %d has moved to position %d.\n", cars[i].id, cars[i].position);
        }
    }
}

void printTrafficStatus(TrafficLight lights[], Car cars[], int numLights, int numCars) {
    for (int i = 0; i < numLights; i++) {
        printf("Traffic Light %d: %s\n", lights[i].id, 
            lights[i].state == RED ? "RED" :
            lights[i].state == GREEN ? "GREEN" : "YELLOW");
    }
    for (int i = 0; i < numCars; i++) {
        printf("Car %d is at position %d.\n", cars[i].id, cars[i].position);
    }
}