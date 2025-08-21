//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 5
#define MAX_LANE 3

typedef struct Car {
    int lane;
    int position;
    int speed;
    int direction;
} Car;

Car cars[MAX_CARS];

void simulateTrafficFlow() {
    // Seed the random number generator
    srand(time(NULL));

    // Move each car forward
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].position++;

        // Change lane randomly
        if (rand() % 10 == 0) {
            cars[i].lane = (cars[i].lane + 1) % MAX_LANE;
        }

        // Adjust speed randomly
        if (rand() % 5 == 0) {
            cars[i].speed++;
        }

        // Check if the car has reached the end of the road
        if (cars[i].position >= 100) {
            // Park the car
            cars[i].position = 0;
            // Change direction randomly
            cars[i].direction = (rand() % 2) ? -1 : 1;
        }
    }
}

int main() {
    // Initialize the cars
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].lane = rand() % MAX_LANE;
        cars[i].position = rand() % 100;
        cars[i].speed = rand() % 5;
        cars[i].direction = (rand() % 2) ? -1 : 1;
    }

    // Simulate traffic flow
    simulateTrafficFlow();

    // Print the final positions of the cars
    for (int i = 0; i < MAX_CARS; i++) {
        printf("Car %d: lane %d, position %d\n", i, cars[i].lane, cars[i].position);
    }

    return 0;
}