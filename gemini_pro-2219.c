//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of cars that can be in the simulation
#define MAX_CARS 100

// Define the maximum number of lanes that can be in the simulation
#define MAX_LANES 10

// Define the maximum speed that a car can travel
#define MAX_SPEED 100

// Define the probability that a car will change lanes
#define LANE_CHANGE_PROBABILITY 0.1

// Define the probability that a car will slow down
#define SLOW_DOWN_PROBABILITY 0.2

// Define the probability that a car will speed up
#define SPEED_UP_PROBABILITY 0.3

// Define the probability that a car will exit the simulation
#define EXIT_PROBABILITY 0.4

// Create a struct to represent a car
typedef struct car {
    int id;
    int lane;
    int speed;
    int next_lane;
    int next_speed;
} car;

// Create a struct to represent the simulation
typedef struct simulation {
    int num_cars;
    int num_lanes;
    car cars[MAX_CARS];
} simulation;

// Initialize the simulation
void init_simulation(simulation *sim) {
    // Set the number of cars and lanes
    sim->num_cars = 10;
    sim->num_lanes = 3;

    // Create the cars
    for (int i = 0; i < sim->num_cars; i++) {
        sim->cars[i].id = i;
        sim->cars[i].lane = rand() % sim->num_lanes;
        sim->cars[i].speed = rand() % MAX_SPEED;
        sim->cars[i].next_lane = -1;
        sim->cars[i].next_speed = -1;
    }
}

// Update the simulation
void update_simulation(simulation *sim) {
    // Update the cars
    for (int i = 0; i < sim->num_cars; i++) {
        // Check if the car is going to change lanes
        if (rand() < LANE_CHANGE_PROBABILITY) {
            sim->cars[i].next_lane = rand() % sim->num_lanes;
        }

        // Check if the car is going to slow down
        if (rand() < SLOW_DOWN_PROBABILITY) {
            sim->cars[i].next_speed = sim->cars[i].speed - 1;
        }

        // Check if the car is going to speed up
        if (rand() < SPEED_UP_PROBABILITY) {
            sim->cars[i].next_speed = sim->cars[i].speed + 1;
        }

        // Check if the car is going to exit the simulation
        if (rand() < EXIT_PROBABILITY) {
            sim->cars[i].next_lane = -1;
            sim->cars[i].next_speed = -1;
        }

        // Update the car's position
        sim->cars[i].lane = sim->cars[i].next_lane;
        sim->cars[i].speed = sim->cars[i].next_speed;
    }
}

// Print the simulation
void print_simulation(simulation *sim) {
    // Print the header
    printf("Simulation:\n");
    printf("Number of cars: %d\n", sim->num_cars);
    printf("Number of lanes: %d\n", sim->num_lanes);

    // Print the cars
    for (int i = 0; i < sim->num_cars; i++) {
        printf("Car %d: lane %d, speed %d\n", sim->cars[i].id, sim->cars[i].lane, sim->cars[i].speed);
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create the simulation
    simulation sim;

    // Initialize the simulation
    init_simulation(&sim);

    // Update the simulation
    update_simulation(&sim);

    // Print the simulation
    print_simulation(&sim);

    return 0;
}