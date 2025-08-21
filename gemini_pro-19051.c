//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: invasive
// You are trapped in a traffic jam and you want to get out of there ASAP.
// You are not going to wait patiently in line like everyone else.
// You will find a way to cut the line and get to your destination first.

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of cars in the traffic jam
#define NUM_CARS 100

// Define the maximum speed of a car
#define MAX_SPEED 100

// Define the minimum speed of a car
#define MIN_SPEED 10

// Define the probability of a car changing lanes
#define LANE_CHANGE_PROBABILITY 0.1

// Define the probability of a car speeding up
#define SPEED_UP_PROBABILITY 0.2

// Define the probability of a car slowing down
#define SLOW_DOWN_PROBABILITY 0.3

// Create a struct to represent a car
typedef struct car {
    int id;
    int lane;
    int speed;
} car;

// Create an array of cars
car cars[NUM_CARS];

// Initialize the cars
void init_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].id = i;
        cars[i].lane = rand() % 3;
        cars[i].speed = rand() % (MAX_SPEED - MIN_SPEED) + MIN_SPEED;
    }
}

// Update the state of the cars
void update_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        // Check if the car is going to change lanes
        if (rand() < LANE_CHANGE_PROBABILITY) {
            cars[i].lane = (cars[i].lane + 1) % 3;
        }

        // Check if the car is going to speed up
        if (rand() < SPEED_UP_PROBABILITY) {
            cars[i].speed++;
        }

        // Check if the car is going to slow down
        if (rand() < SLOW_DOWN_PROBABILITY) {
            cars[i].speed--;
        }

        // Make sure the car's speed is within the limits
        cars[i].speed = fmax(MIN_SPEED, fmin(MAX_SPEED, cars[i].speed));
    }
}

// Print the state of the cars
void print_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        printf("Car %d: lane %d, speed %d\n", cars[i].id, cars[i].lane, cars[i].speed);
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the cars
    init_cars();

    // Update the cars until one of them reaches the end of the traffic jam
    while (1) {
        // Update the state of the cars
        update_cars();

        // Print the state of the cars
        print_cars();

        // Check if any of the cars have reached the end of the traffic jam
        for (int i = 0; i < NUM_CARS; i++) {
            if (cars[i].lane == 2 && cars[i].speed == 0) {
                printf("Car %d has reached the end of the traffic jam!\n", cars[i].id);
                return 0;
            }
        }
    }

    return 0;
}