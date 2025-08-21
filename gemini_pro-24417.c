//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_LANES 4
#define NUM_CARS 50
#define MAX_SPEED 10

typedef struct {
    int lane;
    int position;
    int speed;
} car;

void initialize_cars(car *cars) {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].lane = rand() % NUM_LANES;
        cars[i].position = rand() % 100;
        cars[i].speed = rand() % MAX_SPEED;
    }
}

void update_cars(car *cars) {
    for (int i = 0; i < NUM_CARS; i++) {
        // Update the car's position
        cars[i].position += cars[i].speed;

        // Check if the car has reached the end of the road
        if (cars[i].position >= 100) {
            cars[i].position = 0;
        }

        // Check if the car is too close to the car in front of it
        if (i > 0 && cars[i].position < cars[i - 1].position) {
            // Slow down the car
            cars[i].speed--;
        }

        // Check if the car can change lanes
        if (cars[i].lane > 0 && cars[i].position > cars[i - 1].position) {
            // Move the car to the left lane
            cars[i].lane--;
        } else if (cars[i].lane < NUM_LANES - 1 && cars[i].position < cars[i + 1].position) {
            // Move the car to the right lane
            cars[i].lane++;
        }
    }
}

void display_cars(car *cars) {
    for (int i = 0; i < NUM_LANES; i++) {
        printf("Lane %d: ", i);
        for (int j = 0; j < NUM_CARS; j++) {
            if (cars[j].lane == i) {
                printf("%d ", cars[j].position);
            }
        }
        printf("\n");
    }
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create an array of cars
    car cars[NUM_CARS];

    // Initialize the cars
    initialize_cars(cars);

    // Update the cars
    for (int i = 0; i < 1000; i++) {
        update_cars(cars);
    }

    // Display the cars
    display_cars(cars);

    return 0;
}