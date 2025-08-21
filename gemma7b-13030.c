//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_LANES 3
#define NUM_CARS 10

typedef struct Car {
    int lane;
    int position;
    int speed;
    int direction;
} Car;

void simulateTrafficFlow(Car cars[], int numCars) {
    // Initialize traffic light status
    int trafficLightStatus = 0;

    // Simulate time
    int time = 0;

    // While traffic light is not green or there are cars on the road
    while (trafficLightStatus != 2 || numCars > 0) {
        // Update car positions and speeds
        for (int i = 0; i < numCars; i++) {
            cars[i].position += cars[i].speed * time;

            // Check if car has reached its destination
            if (cars[i].position >= 100) {
                // Car reaches destination, exit the lane
                cars[i].lane = -1;
                numCars--;
            }
        }

        // Update traffic light status
        time++;
        if (time % 5 == 0) {
            trafficLightStatus = (trafficLightStatus + 1) % 3;
        }

        // Print traffic flow
        printf("Time: %d\n", time);
        printf("Lane 1: ");
        for (int i = 0; i < numCars; i++) {
            if (cars[i].lane == 0) {
                printf("%d ", cars[i].position);
            }
        }
        printf("\n");
        printf("Lane 2: ");
        for (int i = 0; i < numCars; i++) {
            if (cars[i].lane == 1) {
                printf("%d ", cars[i].position);
            }
        }
        printf("\n");
        printf("Lane 3: ");
        for (int i = 0; i < numCars; i++) {
            if (cars[i].lane == 2) {
                printf("%d ", cars[i].position);
            }
        }
        printf("\n");
    }

    // Print final traffic flow
    printf("Time: %d\n", time);
    printf("Lane 1: ");
    for (int i = 0; i < numCars; i++) {
        if (cars[i].lane == 0) {
            printf("%d ", cars[i].position);
        }
    }
    printf("\n");
    printf("Lane 2: ");
    for (int i = 0; i < numCars; i++) {
        if (cars[i].lane == 1) {
            printf("%d ", cars[i].position);
        }
    }
    printf("\n");
    printf("Lane 3: ");
    for (int i = 0; i < numCars; i++) {
        if (cars[i].lane == 2) {
            printf("%d ", cars[i].position);
        }
    }
    printf("\n");
}

int main() {
    // Create an array of cars
    Car cars[NUM_CARS];

    // Initialize the cars
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].lane = rand() % NUM_LANES;
        cars[i].position = rand() % 100;
        cars[i].speed = rand() % 5 + 1;
        cars[i].direction = rand() % 2;
    }

    // Simulate traffic flow
    simulateTrafficFlow(cars, NUM_CARS);

    return 0;
}