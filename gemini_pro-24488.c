//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of cars in the simulation
#define MAX_CARS 100

// Define the maximum speed of a car
#define MAX_SPEED 10

// Define the probability of a car changing lanes
#define LANE_CHANGE_PROBABILITY 0.1

// Define the length of the road
#define ROAD_LENGTH 1000

// Define the number of lanes on the road
#define NUM_LANES 3

// Define the structure of a car
typedef struct car {
    int id;             // The ID of the car
    int speed;          // The speed of the car
    int lane;           // The lane of the car
    int position;       // The position of the car on the road
} car;

// Define the structure of the simulation
typedef struct simulation {
    car cars[MAX_CARS];  // The array of cars in the simulation
    int num_cars;        // The number of cars in the simulation
    int time;            // The time of the simulation
} simulation;

// Initialize the simulation
void init_simulation(simulation *sim) {
    // Set the number of cars in the simulation
    sim->num_cars = MAX_CARS;

    // Initialize the cars in the simulation
    for (int i = 0; i < sim->num_cars; i++) {
        // Set the ID of the car
        sim->cars[i].id = i;

        // Set the speed of the car
        sim->cars[i].speed = rand() % MAX_SPEED + 1;

        // Set the lane of the car
        sim->cars[i].lane = rand() % NUM_LANES;

        // Set the position of the car
        sim->cars[i].position = rand() % ROAD_LENGTH;
    }

    // Set the time of the simulation
    sim->time = 0;
}

// Update the simulation
void update_simulation(simulation *sim) {
    // Update the time of the simulation
    sim->time++;

    // Update the cars in the simulation
    for (int i = 0; i < sim->num_cars; i++) {
        // Update the speed of the car
        sim->cars[i].speed += (rand() % 3) - 1;

        // Update the lane of the car
        if (rand() % 100 < LANE_CHANGE_PROBABILITY) {
            sim->cars[i].lane += (rand() % 3) - 1;
        }

        // Update the position of the car
        sim->cars[i].position += sim->cars[i].speed;

        // Wrap around the car if it reaches the end of the road
        if (sim->cars[i].position >= ROAD_LENGTH) {
            sim->cars[i].position -= ROAD_LENGTH;
        }
    }
}

// Draw the simulation
void draw_simulation(simulation *sim) {
    // Clear the screen
    system("clear");

    // Draw the road
    for (int i = 0; i < ROAD_LENGTH; i++) {
        printf("-");
    }
    printf("\n");

    // Draw the cars
    for (int i = 0; i < sim->num_cars; i++) {
        for (int j = 0; j < sim->cars[i].position; j++) {
            printf(" ");
        }
        printf("C");
    }
    printf("\n");

    // Draw the time
    printf("Time: %d\n", sim->time);
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the simulation
    simulation sim;
    init_simulation(&sim);

    // Update and draw the simulation
    while (1) {
        update_simulation(&sim);
        draw_simulation(&sim);

        // Sleep for 100 milliseconds
        usleep(100000);
    }

    return 0;
}