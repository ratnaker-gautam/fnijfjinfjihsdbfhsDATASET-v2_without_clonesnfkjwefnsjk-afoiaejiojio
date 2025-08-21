//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define NUM_LANES 3
#define NUM_CARS 100
#define MAX_SPEED 10

typedef struct {
    int x;
    int y;
    int speed;
    int lane;
} car;

car cars[NUM_CARS];

void initialize_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].x = rand() % 1000;
        cars[i].y = rand() % 1000;
        cars[i].speed = rand() % MAX_SPEED;
        cars[i].lane = rand() % NUM_LANES;
    }
}

void update_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        // Update the car's position
        cars[i].x += cars[i].speed;

        // Check if the car has reached the end of the road
        if (cars[i].x > 1000) {
            // Reset the car's position
            cars[i].x = 0;
        }

        // Check if the car is in the same lane as another car
        for (int j = 0; j < NUM_CARS; j++) {
            if (i != j && cars[i].lane == cars[j].lane && cars[i].x < cars[j].x) {
                // Slow down the car
                cars[i].speed--;
            }
        }
    }
}

void display_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        printf("Car %d: (%d, %d, %d, %d)\n", i, cars[i].x, cars[i].y, cars[i].speed, cars[i].lane);
    }
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the cars
    initialize_cars();

    // Update the cars
    update_cars();

    // Display the cars
    display_cars();

    return 0;
}