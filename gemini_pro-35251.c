//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the maximum number of cars and roads
#define MAX_CARS 100
#define MAX_ROADS 10

// Define the structure of a car
typedef struct {
    int id;
    int speed;
    int direction;
    int position;
} car;

// Define the structure of a road
typedef struct {
    int id;
    int length;
    int capacity;
    int num_cars;
    car *cars;
} road;

// Initialize the simulation
void init_simulation(car *cars, road *roads) {
    // Initialize the cars
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].id = i;
        cars[i].speed = rand() % 10 + 1;
        cars[i].direction = rand() % 2;
        cars[i].position = rand() % 100;
    }

    // Initialize the roads
    for (int i = 0; i < MAX_ROADS; i++) {
        roads[i].id = i;
        roads[i].length = rand() % 100 + 1;
        roads[i].capacity = rand() % 10 + 1;
        roads[i].num_cars = 0;
        roads[i].cars = NULL;
    }
}

// Update the simulation
void update_simulation(car *cars, road *roads) {
    // Move the cars
    for (int i = 0; i < MAX_CARS; i++) {
        // Check if the car has reached the end of the road
        if (cars[i].position >= roads[cars[i].direction].length) {
            // Wrap the car around to the beginning of the road
            cars[i].position = 0;
        }

        // Move the car forward
        cars[i].position += cars[i].speed;
    }

    // Update the roads
    for (int i = 0; i < MAX_ROADS; i++) {
        // Count the number of cars on the road
        roads[i].num_cars = 0;
        for (int j = 0; j < MAX_CARS; j++) {
            if (cars[j].direction == i) {
                roads[i].num_cars++;
            }
        }

        // Check if the road is congested
        if (roads[i].num_cars > roads[i].capacity) {
            // Slow down the cars on the road
            for (int j = 0; j < MAX_CARS; j++) {
                if (cars[j].direction == i) {
                    cars[j].speed = 1;
                }
            }
        } else {
            // Speed up the cars on the road
            for (int j = 0; j < MAX_CARS; j++) {
                if (cars[j].direction == i) {
                    cars[j].speed = rand() % 10 + 1;
                }
            }
        }
    }
}

// Print the simulation
void print_simulation(car *cars, road *roads) {
    // Print the cars
    printf("Cars:\n");
    for (int i = 0; i < MAX_CARS; i++) {
        printf("Car %d: speed = %d, direction = %d, position = %d\n", cars[i].id, cars[i].speed, cars[i].direction, cars[i].position);
    }

    // Print the roads
    printf("\nRoads:\n");
    for (int i = 0; i < MAX_ROADS; i++) {
        printf("Road %d: length = %d, capacity = %d, num_cars = %d\n", roads[i].id, roads[i].length, roads[i].capacity, roads[i].num_cars);
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the cars and roads
    car cars[MAX_CARS];
    road roads[MAX_ROADS];
    init_simulation(cars, roads);

    // Update the simulation
    for (int i = 0; i < 100; i++) {
        update_simulation(cars, roads);
    }

    // Print the simulation
    print_simulation(cars, roads);

    return 0;
}