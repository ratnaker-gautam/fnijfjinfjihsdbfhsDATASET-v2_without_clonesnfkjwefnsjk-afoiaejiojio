//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the number of lanes and the length of the road
#define NUM_LANES 3
#define ROAD_LENGTH 1000

// Define the maximum speed of a car
#define MAX_SPEED 100

// Define the probability of a car changing lanes
#define LANE_CHANGE_PROBABILITY 0.1

// Define the probability of a car slowing down
#define SLOW_DOWN_PROBABILITY 0.05

// Define the probability of a car speeding up
#define SPEED_UP_PROBABILITY 0.05

// Create a struct to represent a car
typedef struct car {
    int lane; // The lane the car is in
    int position; // The position of the car along the road
    int speed; // The speed of the car
} car;

// Create an array of cars
car cars[100];

// Initialize the cars
void init_cars() {
    for (int i = 0; i < 100; i++) {
        cars[i].lane = rand() % NUM_LANES;
        cars[i].position = rand() % ROAD_LENGTH;
        cars[i].speed = rand() % MAX_SPEED;
    }
}

// Update the position of the cars
void update_cars() {
    for (int i = 0; i < 100; i++) {
        // Move the car forward
        cars[i].position += cars[i].speed;

        // Check if the car has reached the end of the road
        if (cars[i].position >= ROAD_LENGTH) {
            cars[i].position = 0;
        }

        // Check if the car is too close to the car in front of it
        if (i > 0 && cars[i].position - cars[i - 1].position < 10) {
            // Slow down the car
            cars[i].speed -= 10;
        }

        // Check if the car is too far from the car in front of it
        if (i > 0 && cars[i].position - cars[i - 1].position > 20) {
            // Speed up the car
            cars[i].speed += 10;
        }

        // Check if the car should change lanes
        if (rand() % 100 < LANE_CHANGE_PROBABILITY) {
            // Change the car's lane
            cars[i].lane = rand() % NUM_LANES;
        }

        // Check if the car should slow down
        if (rand() % 100 < SLOW_DOWN_PROBABILITY) {
            // Slow down the car
            cars[i].speed -= 10;
        }

        // Check if the car should speed up
        if (rand() % 100 < SPEED_UP_PROBABILITY) {
            // Speed up the car
            cars[i].speed += 10;
        }
    }
}

// Draw the cars
void draw_cars() {
    for (int i = 0; i < 100; i++) {
        // Draw the car in its lane
        for (int j = 0; j < NUM_LANES; j++) {
            if (j == cars[i].lane) {
                printf("*");
            } else {
                printf(" ");
            }
        }

        // Move to the next line
        printf("\n");
    }
}

// Main function
int main() {
    // Initialize the cars
    init_cars();

    // Update the cars
    update_cars();

    // Draw the cars
    draw_cars();

    return 0;
}