//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARS 100
#define ROAD_LENGTH 1000
#define MAX_SPEED 100
#define MIN_SPEED 10
#define PROB_ACCELERATE 0.1
#define PROB_DECELERATE 0.1

typedef struct car {
    int position;
    int speed;
} car;

void initialize_cars(car *cars) {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].position = rand() % ROAD_LENGTH;
        cars[i].speed = rand() % (MAX_SPEED - MIN_SPEED) + MIN_SPEED;
    }
}

void update_cars(car *cars) {
    for (int i = 0; i < NUM_CARS; i++) {
        // Update the car's position
        cars[i].position += cars[i].speed;

        // Wrap the car around to the beginning of the road if it goes off the end
        if (cars[i].position >= ROAD_LENGTH) {
            cars[i].position -= ROAD_LENGTH;
        }

        // Accelerate or decelerate the car with a certain probability
        if (rand() < PROB_ACCELERATE * RAND_MAX) {
            cars[i].speed++;
        } else if (rand() < PROB_DECELERATE * RAND_MAX) {
            cars[i].speed--;
        }

        // Ensure the speed is within the valid range
        if (cars[i].speed < MIN_SPEED) {
            cars[i].speed = MIN_SPEED;
        } else if (cars[i].speed > MAX_SPEED) {
            cars[i].speed = MAX_SPEED;
        }
    }
}

void print_cars(car *cars) {
    for (int i = 0; i < NUM_CARS; i++) {
        printf("Car %d: position = %d, speed = %d\n", i, cars[i].position, cars[i].speed);
    }
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create an array of cars
    car cars[NUM_CARS];

    // Initialize the cars
    initialize_cars(cars);

    // Update the cars for a certain number of time steps
    for (int t = 0; t < 1000; t++) {
        update_cars(cars);
    }

    // Print the final state of the cars
    print_cars(cars);

    return 0;
}