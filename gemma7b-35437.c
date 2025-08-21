//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: real-life
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAX_CARS 10
#define MAX_LANE 3

typedef struct Car {
    int lane;
    int position;
    int speed;
    int direction;
} Car;

void simulateTrafficFlow(Car cars[], int numCars) {
    // Define traffic light timing
    int timer = 0;
    int redLightTime = 3;
    int yellowLightTime = 2;
    int greenLightTime = 5;

    // Simulate traffic light changes
    while (1) {
        // Red light
        if (timer % redLightTime == 0) {
            for (int i = 0; i < numCars; i++) {
                cars[i].direction = -1;
            }
        }

        // Yellow light
        else if (timer % (redLightTime + yellowLightTime) == 0) {
            for (int i = 0; i < numCars; i++) {
                cars[i].direction = 0;
            }
        }

        // Green light
        else if (timer % (redLightTime + yellowLightTime + greenLightTime) == 0) {
            for (int i = 0; i < numCars; i++) {
                cars[i].direction = 1;
            }
        }

        // Increment timer
        timer++;

        // Pause for a bit
        sleep(1);
    }
}

int main() {
    // Create an array of cars
    Car cars[MAX_CARS];

    // Initialize the cars
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].lane = rand() % MAX_LANE;
        cars[i].position = rand() % 100;
        cars[i].speed = rand() % 10;
        cars[i].direction = 1;
    }

    // Simulate traffic flow
    simulateTrafficFlow(cars, MAX_CARS);

    return 0;
}