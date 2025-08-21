//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 100
#define MAX_SPEED 10

typedef struct {
    int speed;
    int position;
} Car;

int main() {
    srand(time(NULL));

    Car cars[MAX_CARS];

    // Randomly initialize the cars
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].speed = rand() % MAX_SPEED + 1;
        cars[i].position = rand() % 1000;
    }

    // Simulate the traffic flow for 1000 time units
    for (int t = 0; t < 1000; t++) {
        // Update the position of each car
        for (int i = 0; i < MAX_CARS; i++) {
            cars[i].position += cars[i].speed;

            // Check if the car has reached the end of the road
            if (cars[i].position >= 1000) {
                cars[i].position = 0;
            }
        }

        // Check for collisions
        for (int i = 0; i < MAX_CARS; i++) {
            for (int j = i + 1; j < MAX_CARS; j++) {
                if (cars[i].position == cars[j].position) {
                    // Collision!
                    printf("Collision between cars %d and %d at time %d\n", i, j, t);

                    // Reset the cars to their initial positions
                    cars[i].position = rand() % 1000;
                    cars[j].position = rand() % 1000;
                }
            }
        }

        // Print the current state of the traffic flow
        printf("Time %d:\n", t);
        for (int i = 0; i < MAX_CARS; i++) {
            printf("Car %d: speed %d, position %d\n", i, cars[i].speed, cars[i].position);
        }
    }

    return 0;
}