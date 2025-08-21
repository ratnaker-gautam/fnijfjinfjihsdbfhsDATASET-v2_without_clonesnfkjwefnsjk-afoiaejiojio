//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>

#define ROAD_LENGTH 1000
#define NUM_CARS 100

typedef struct car {
    int position;
    int speed;
} car;

int main() {
    // Initialize the road
    int road[ROAD_LENGTH];
    for (int i = 0; i < ROAD_LENGTH; i++) {
        road[i] = 0;
    }

    // Initialize the cars
    car cars[NUM_CARS];
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].position = rand() % ROAD_LENGTH;
        cars[i].speed = rand() % 10 + 1;
    }

    // Run the simulation
    int time = 0;
    while (time < 1000) {
        // Update the positions of the cars
        for (int i = 0; i < NUM_CARS; i++) {
            cars[i].position += cars[i].speed;

            // Check if the car has reached the end of the road
            if (cars[i].position >= ROAD_LENGTH) {
                cars[i].position = 0;
            }

            // Check if the car has collided with another car
            for (int j = i + 1; j < NUM_CARS; j++) {
                if (cars[i].position == cars[j].position) {
                    // The cars have collided!
                    printf("Oh no! Two cars have crashed at position %d!\n", cars[i].position);

                    // Exit the simulation
                    return 0;
                }
            }
        }

        // Print the road
        printf("Time: %d\n", time);
        for (int i = 0; i < ROAD_LENGTH; i++) {
            if (road[i] == 0) {
                printf("-");
            } else {
                printf("C");
            }
        }
        printf("\n");

        // Increment the time
        time++;
    }

    // No collisions occurred!
    printf("The simulation completed successfully!\n");

    return 0;
}