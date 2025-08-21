//Code Llama-13B DATASET v1.0 Category: Traffic Flow Simulation ; Style: minimalist
// Traffic Flow Simulation
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of cars and lanes
#define CARS 100
#define LANES 4

// Define the speed of the cars
#define SPEED 50

// Define the time step
#define TIME_STEP 1

// Define the road length
#define ROAD_LENGTH 1000

// Define the position of each car
int pos[CARS];

// Define the direction of each car
int dir[CARS];

// Define the speed of each car
int speed[CARS];

// Initialize the cars
void init_cars() {
    int i;
    for (i = 0; i < CARS; i++) {
        pos[i] = ROAD_LENGTH * (rand() / (RAND_MAX + 1.0));
        dir[i] = (rand() % 2) * 2 - 1;
        speed[i] = SPEED * (rand() / (RAND_MAX + 1.0));
    }
}

// Move the cars
void move_cars() {
    int i;
    for (i = 0; i < CARS; i++) {
        pos[i] += speed[i] * TIME_STEP * dir[i];
        if (pos[i] < 0 || pos[i] > ROAD_LENGTH) {
            dir[i] *= -1;
            speed[i] = SPEED * (rand() / (RAND_MAX + 1.0));
        }
    }
}

// Display the cars
void display_cars() {
    int i;
    for (i = 0; i < CARS; i++) {
        printf("Car %d: pos = %d, speed = %d, dir = %d\n", i, pos[i], speed[i], dir[i]);
    }
}

// Main function
int main() {
    init_cars();
    while (1) {
        move_cars();
        display_cars();
    }
    return 0;
}