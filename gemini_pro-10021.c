//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROAD_LENGTH 100
#define NUM_CARS 100
#define CAR_LENGTH 10

typedef struct car {
    int position;
    int speed;
} car;

int main() {
    srand(time(NULL));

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

    // Simulate the traffic flow
    for (int t = 0; t < 1000; t++) {
        // Move the cars
        for (int i = 0; i < NUM_CARS; i++) {
            // Check if the car is at the end of the road
            if (cars[i].position + CAR_LENGTH >= ROAD_LENGTH) {
                cars[i].position = 0;
            } else {
                // Check if the car is behind another car
                int j = i + 1;
                while (j < NUM_CARS && cars[j].position < cars[i].position + CAR_LENGTH) {
                    j++;
                }
                if (j < NUM_CARS) {
                    cars[i].speed = cars[j].speed - 1;
                }
            }

            // Move the car
            cars[i].position += cars[i].speed;
        }

        // Draw the road
        printf("\n");
        for (int i = 0; i < ROAD_LENGTH; i++) {
            for (int j = 0; j < NUM_CARS; j++) {
                if (cars[j].position <= i && cars[j].position + CAR_LENGTH > i) {
                    printf("#");
                } else {
                    printf(" ");
                }
            }
        }
        printf("\n");
    }

    return 0;
}