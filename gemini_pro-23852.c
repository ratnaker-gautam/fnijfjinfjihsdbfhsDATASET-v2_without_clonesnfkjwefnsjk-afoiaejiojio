//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the road network
#define NUM_ROADS 5
#define ROAD_LENGTH 100

// Define the car parameters
#define NUM_CARS 100
#define CAR_LENGTH 5
#define CAR_SPEED_MAX 10

// Define the simulation parameters
#define SIMULATION_TIME 1000

// Create the road network
int roads[NUM_ROADS][ROAD_LENGTH];

// Create the cars
struct car {
    int position;
    int speed;
};

struct car cars[NUM_CARS];

// Initialize the simulation
void init_simulation() {
    // Initialize the road network
    for (int i = 0; i < NUM_ROADS; i++) {
        for (int j = 0; j < ROAD_LENGTH; j++) {
            roads[i][j] = 0;
        }
    }

    // Initialize the cars
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].position = rand() % ROAD_LENGTH;
        cars[i].speed = rand() % CAR_SPEED_MAX;
    }
}

// Update the simulation
void update_simulation() {
    // Update the cars
    for (int i = 0; i < NUM_CARS; i++) {
        // Check if the car is at the end of the road
        if (cars[i].position + CAR_LENGTH >= ROAD_LENGTH) {
            cars[i].position = 0;
        }

        // Check if the car is in front of another car
        int front_car_position = cars[i].position + CAR_LENGTH;
        int front_car_speed = roads[cars[i].position + CAR_LENGTH][0];
        if (front_car_position < ROAD_LENGTH && front_car_speed > 0) {
            cars[i].speed = front_car_speed;
        } else {
            // Accelerate the car
            cars[i].speed++;
            if (cars[i].speed > CAR_SPEED_MAX) {
                cars[i].speed = CAR_SPEED_MAX;
            }
        }

        // Move the car
        cars[i].position += cars[i].speed;
    }

    // Update the road network
    for (int i = 0; i < NUM_ROADS; i++) {
        for (int j = 0; j < ROAD_LENGTH; j++) {
            roads[i][j] = 0;
        }
    }

    // Place the cars on the road network
    for (int i = 0; i < NUM_CARS; i++) {
        for (int j = cars[i].position; j < cars[i].position + CAR_LENGTH; j++) {
            roads[i][j] = 1;
        }
    }
}

// Draw the simulation
void draw_simulation() {
    // Print the road network
    for (int i = 0; i < NUM_ROADS; i++) {
        for (int j = 0; j < ROAD_LENGTH; j++) {
            printf("%d", roads[i][j]);
        }
        printf("\n");
    }

    // Print the cars
    for (int i = 0; i < NUM_CARS; i++) {
        printf("Car %d: position %d, speed %d\n", i, cars[i].position, cars[i].speed);
    }
}

// Main function
int main() {
    // Initialize the simulation
    init_simulation();

    // Run the simulation
    for (int i = 0; i < SIMULATION_TIME; i++) {
        update_simulation();
        draw_simulation();
    }

    return 0;
}