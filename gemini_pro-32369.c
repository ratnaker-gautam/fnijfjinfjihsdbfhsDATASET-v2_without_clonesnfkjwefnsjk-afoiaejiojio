//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_VEHICLES 100 // Number of vehicles in the simulation
#define ROAD_LENGTH 1000 // Length of the road in meters
#define MAX_SPEED 10 // Maximum speed of vehicles in m/s
#define MIN_SPEED 5 // Minimum speed of vehicles in m/s
#define SAFE_DISTANCE 2 // Safe distance between vehicles in meters

// Structure to represent a vehicle
typedef struct {
    int id; // Vehicle ID
    double position; // Position of the vehicle on the road in meters
    double speed; // Speed of the vehicle in m/s
} Vehicle;

// Function to initialize the vehicles
void init_vehicles(Vehicle *vehicles) {
    for (int i = 0; i < NUM_VEHICLES; i++) {
        vehicles[i].id = i;
        vehicles[i].position = rand() % ROAD_LENGTH; // Random initial position
        vehicles[i].speed = (rand() % (MAX_SPEED - MIN_SPEED)) + MIN_SPEED; // Random initial speed
    }
}

// Function to update the positions of the vehicles
void update_positions(Vehicle *vehicles) {
    for (int i = 0; i < NUM_VEHICLES; i++) {
        // Update the position of the vehicle
        vehicles[i].position += vehicles[i].speed;

        // Check if the vehicle has reached the end of the road
        if (vehicles[i].position >= ROAD_LENGTH) {
            vehicles[i].position = 0; // Wrap around to the beginning of the road
        }

        // Check if the vehicle is too close to the vehicle in front
        if (i > 0 && vehicles[i].position - vehicles[i - 1].position < SAFE_DISTANCE) {
            // Slow down the vehicle
            vehicles[i].speed -= 1;

            // If the speed is less than the minimum speed, set it to the minimum speed
            if (vehicles[i].speed < MIN_SPEED) {
                vehicles[i].speed = MIN_SPEED;
            }
        }
    }
}

// Function to print the positions of the vehicles
void print_positions(Vehicle *vehicles) {
    for (int i = 0; i < NUM_VEHICLES; i++) {
        printf("Vehicle %d: Position = %.2f meters, Speed = %.2f m/s\n", vehicles[i].id, vehicles[i].position, vehicles[i].speed);
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create an array of vehicles
    Vehicle vehicles[NUM_VEHICLES];

    // Initialize the vehicles
    init_vehicles(vehicles);

    // Update the positions of the vehicles for 100 time steps
    for (int t = 0; t < 100; t++) {
        update_positions(vehicles);
    }

    // Print the positions of the vehicles
    print_positions(vehicles);

    return 0;
}