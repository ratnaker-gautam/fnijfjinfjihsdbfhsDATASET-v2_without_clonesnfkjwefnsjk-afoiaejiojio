//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define ROAD_LENGTH 20
#define NUM_CARS 5
#define GREEN_LIGHT_DURATION 3
#define RED_LIGHT_DURATION 2

typedef struct {
    int position;
    int isMoving;
} Car;

typedef struct {
    int greenLight; // 1 for green, 0 for red
} TrafficLight;

void initializeTrafficLight(TrafficLight *light) {
    light->greenLight = 1; // Start with green light
}

void initializeCars(Car cars[], int numCars) {
    for (int i = 0; i < numCars; i++) {
        cars[i].position = i; // Initialize positions
        cars[i].isMoving = 1; // All cars are initially moving
    }
}

void moveCars(Car cars[], int numCars, TrafficLight *light) {
    for (int i = 0; i < numCars; i++) {
        if (cars[i].isMoving) {
            if (light->greenLight) {
                if (cars[i].position < ROAD_LENGTH - 1) {
                    cars[i].position++;
                }
            }
        }
    }
}

void printRoad(Car cars[], int numCars) {
    char road[ROAD_LENGTH + 1];
    for (int i = 0; i < ROAD_LENGTH; i++) {
        road[i] = '.';
    }
    road[ROAD_LENGTH] = '\0'; // Null-terminate for printing

    for (int i = 0; i < numCars; i++) {
        if (cars[i].position < ROAD_LENGTH) {
            road[cars[i].position] = 'C'; // Mark car position
        }
    }

    printf("%s\n", road);
}

void toggleTrafficLight(TrafficLight *light) {
    light->greenLight = !light->greenLight; // Toggle light state
}

int main() {
    Car cars[NUM_CARS];
    TrafficLight light;
    initializeTrafficLight(&light);
    initializeCars(cars, NUM_CARS);

    while (1) {
        printRoad(cars, NUM_CARS);
        
        moveCars(cars, NUM_CARS, &light);
        
        sleep(1); // Simulate time passing
        
        if (light.greenLight) {
            printf("Traffic Light: GREEN\n");
        } else {
            printf("Traffic Light: RED\n");
        }

        // Toggle the traffic light's state after some time
        static int timeElapsed = 0;
        timeElapsed++;
        if (light.greenLight && timeElapsed >= GREEN_LIGHT_DURATION) {
            toggleTrafficLight(&light);
            timeElapsed = 0; // Reset time elapsed
        } else if (!light.greenLight && timeElapsed >= RED_LIGHT_DURATION) {
            toggleTrafficLight(&light);
            timeElapsed = 0; // Reset time elapsed
        }

        printf("\n");
    }
    return 0;
}