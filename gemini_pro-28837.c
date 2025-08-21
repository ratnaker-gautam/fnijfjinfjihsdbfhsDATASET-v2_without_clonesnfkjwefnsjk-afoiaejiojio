//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: unmistakable
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROAD_LENGTH 100  // Length of the road in meters
#define NUM_VEHICLES 100  // Number of vehicles on the road
#define MAX_SPEED 30  // Maximum speed of vehicles in m/s

// Structure to represent a vehicle
typedef struct vehicle {
    int id;  // Vehicle ID
    int position;  // Vehicle position in meters from the start of the road
    int speed;  // Vehicle speed in m/s
    bool has_passed;  // Flag indicating whether the vehicle has passed the end of the road
} vehicle;

// Function to initialize the positions and speeds of vehicles randomly
void initialize_vehicles(vehicle *vehicles, int num_vehicles) {
    for (int i = 0; i < num_vehicles; i++) {
        // Generate a random position between 0 and ROAD_LENGTH
        vehicles[i].position = rand() % ROAD_LENGTH;

        // Generate a random speed between 0 and MAX_SPEED
        vehicles[i].speed = rand() % MAX_SPEED;

        // Set the has_passed flag to false initially
        vehicles[i].has_passed = false;
    }
}

// Function to move the vehicles forward by one step
void move_vehicles(vehicle *vehicles, int num_vehicles) {
    for (int i = 0; i < num_vehicles; i++) {
        // If the vehicle has not passed the end of the road, move it forward by its speed
        if (!vehicles[i].has_passed) {
            vehicles[i].position += vehicles[i].speed;

            // If the vehicle has reached the end of the road, set the has_passed flag to true
            if (vehicles[i].position >= ROAD_LENGTH) {
                vehicles[i].has_passed = true;
            }
        }
    }
}

// Function to print the positions of vehicles on the road
void print_vehicles(vehicle *vehicles, int num_vehicles) {
    // Clear the console
    system("clear");

    // Print the road
    printf("________________________________________________________________________________\n");

    // Print the vehicles
    for (int i = 0; i < num_vehicles; i++) {
        // If the vehicle has not passed the end of the road, print it at its current position
        if (!vehicles[i].has_passed) {
            printf("| ");
            for (int j = 0; j < vehicles[i].position; j++) {
                printf(" ");
            }
            printf("V");
        }
    }

    // Print the end of the road
    printf("|\n");
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create an array of vehicles
    vehicle vehicles[NUM_VEHICLES];

    // Initialize the vehicles
    initialize_vehicles(vehicles, NUM_VEHICLES);

    // Run the simulation until all vehicles have passed the end of the road
    while (true) {
        // Move the vehicles forward by one step
        move_vehicles(vehicles, NUM_VEHICLES);

        // Check if all vehicles have passed the end of the road
        bool all_passed = true;
        for (int i = 0; i < NUM_VEHICLES; i++) {
            if (!vehicles[i].has_passed) {
                all_passed = false;
                break;
            }
        }

        // If all vehicles have passed the end of the road, exit the simulation
        if (all_passed) {
            break;
        }

        // Print the positions of the vehicles
        print_vehicles(vehicles, NUM_VEHICLES);
    }

    return 0;
}