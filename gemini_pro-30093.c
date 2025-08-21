//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ROAD_LENGTH 1000
#define MAX_CARS 100

typedef struct car {
    int position;
    int speed;
} car_t;

int main() {
    // Initialize the road
    car_t road[ROAD_LENGTH];
    for (int i = 0; i < ROAD_LENGTH; i++) {
        road[i].position = 0;
        road[i].speed = 0;
    }

    // Initialize the cars
    car_t cars[MAX_CARS];
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].position = 0;
        cars[i].speed = 0;
    }

    // Initialize the random number generator
    srand(time(NULL));

    // Start the simulation
    int time = 0;
    while (time < 1000) {
        // Update the cars
        for (int i = 0; i < MAX_CARS; i++) {
            // If the car is stopped, start it moving
            if (cars[i].speed == 0) {
                cars[i].speed = rand() % 10 + 1;
            }

            // Move the car forward
            cars[i].position += cars[i].speed;

            // Check if the car has reached the end of the road
            if (cars[i].position >= ROAD_LENGTH) {
                cars[i].position = 0;
            }

            // Check if the car has crashed into another car
            for (int j = i + 1; j < MAX_CARS; j++) {
                if (cars[i].position == cars[j].position) {
                    cars[i].speed = 0;
                    cars[j].speed = 0;
                }
            }
        }

        // Update the road
        for (int i = 0; i < ROAD_LENGTH; i++) {
            road[i].position = 0;
            road[i].speed = 0;
        }

        // Place the cars on the road
        for (int i = 0; i < MAX_CARS; i++) {
            road[cars[i].position].position = cars[i].position;
            road[cars[i].position].speed = cars[i].speed;
        }

        // Print the road
        for (int i = 0; i < ROAD_LENGTH; i++) {
            if (road[i].position > 0) {
                printf("|");
            } else {
                printf(" ");
            }
        }
        printf("\n");

        // Increment the time
        time++;
    }

    return 0;
}