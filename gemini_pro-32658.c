//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of lanes and the length of the road
#define NUM_LANES 3
#define ROAD_LENGTH 100

// Define the possible states of a car
#define CAR_STATE_STOPPED 0
#define CAR_STATE_MOVING 1

// Define the structure of a car
typedef struct car {
    int state;
    int lane;
    int position;
} car;

// Create an array of cars
car cars[100];

// Initialize the cars
void init_cars() {
    for (int i = 0; i < 100; i++) {
        cars[i].state = CAR_STATE_STOPPED;
        cars[i].lane = rand() % NUM_LANES;
        cars[i].position = rand() % ROAD_LENGTH;
    }
}

// Update the state of the cars
void update_cars() {
    for (int i = 0; i < 100; i++) {
        // If the car is stopped, check if it can move
        if (cars[i].state == CAR_STATE_STOPPED) {
            // Check if the car in front of it is stopped
            if (i > 0 && cars[i - 1].state == CAR_STATE_STOPPED) {
                // If the car in front of it is stopped, stay stopped
                continue;
            } else {
                // If the car in front of it is moving, start moving
                cars[i].state = CAR_STATE_MOVING;
            }
        }

        // If the car is moving, check if it can change lanes
        if (cars[i].state == CAR_STATE_MOVING) {
            // Check if the lane to the left or right is empty
            if (cars[i].lane > 0 && cars[i - 1].state == CAR_STATE_STOPPED) {
                // If the lane to the left is empty, move to the left
                cars[i].lane--;
            } else if (cars[i].lane < NUM_LANES - 1 && cars[i + 1].state == CAR_STATE_STOPPED) {
                // If the lane to the right is empty, move to the right
                cars[i].lane++;
            }
        }

        // Move the car forward
        cars[i].position++;

        // If the car has reached the end of the road, stop it
        if (cars[i].position >= ROAD_LENGTH) {
            cars[i].state = CAR_STATE_STOPPED;
        }
    }
}

// Draw the road
void draw_road() {
    // Draw the top of the road
    printf("+");
    for (int i = 0; i < ROAD_LENGTH; i++) {
        printf("-");
    }
    printf("+\n");

    // Draw the lanes
    for (int i = 0; i < NUM_LANES; i++) {
        printf("|");
        for (int j = 0; j < ROAD_LENGTH; j++) {
            // Check if there is a car in this lane at this position
            int car_found = 0;
            for (int k = 0; k < 100; k++) {
                if (cars[k].lane == i && cars[k].position == j) {
                    printf("X");
                    car_found = 1;
                    break;
                }
            }

            // If there is no car in this lane at this position, draw a space
            if (!car_found) {
                printf(" ");
            }
        }
        printf("|\n");
    }

    // Draw the bottom of the road
    printf("+");
    for (int i = 0; i < ROAD_LENGTH; i++) {
        printf("-");
    }
    printf("+\n");
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the cars
    init_cars();

    // Main loop
    while (1) {
        // Update the state of the cars
        update_cars();

        // Draw the road
        draw_road();

        // Sleep for a short period of time
        usleep(100000);
    }

    return 0;
}