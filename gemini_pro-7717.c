//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 100
#define MAX_SPEED 100
#define MIN_SPEED 10
#define MAX_DISTANCE 1000
#define MIN_DISTANCE 100

typedef struct car {
    int id;
    int speed;
    int distance;
    int lane;
} car;

car cars[MAX_CARS];

void init_cars() {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].id = i;
        cars[i].speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
        cars[i].distance = rand() % (MAX_DISTANCE - MIN_DISTANCE + 1) + MIN_DISTANCE;
        cars[i].lane = rand() % 3;
    }
}

void print_cars() {
    printf("ID\tSpeed\tDistance\tLane\n");
    for (int i = 0; i < MAX_CARS; i++) {
        printf("%d\t%d\t%d\t%d\n", cars[i].id, cars[i].speed, cars[i].distance, cars[i].lane);
    }
}

void update_cars() {
    for (int i = 0; i < MAX_CARS; i++) {
        // Update the distance of the car
        cars[i].distance += cars[i].speed;

        // Check if the car has reached its destination
        if (cars[i].distance >= MAX_DISTANCE) {
            // Reset the car's distance and speed
            cars[i].distance = 0;
            cars[i].speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
        }

        // Check if the car is too close to the car in front of it
        if (i > 0 && cars[i].distance < cars[i-1].distance) {
            // Slow down the car
            cars[i].speed -= 1;
        }

        // Check if the car can change lanes
        if (cars[i].lane > 0 && cars[i].distance > cars[i-1].distance) {
            // Change lanes
            cars[i].lane -= 1;
        } else if (cars[i].lane < 2 && cars[i].distance < cars[i+1].distance) {
            // Change lanes
            cars[i].lane += 1;
        }
    }
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the cars
    init_cars();

    // Print the initial state of the cars
    print_cars();

    // Update the cars
    update_cars();

    // Print the final state of the cars
    print_cars();

    return 0;
}