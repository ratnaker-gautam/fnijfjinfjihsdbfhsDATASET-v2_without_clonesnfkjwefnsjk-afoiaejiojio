//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of lanes and the length of the road
#define NUM_LANES 3
#define ROAD_LENGTH 100

// Define the types of vehicles
typedef enum { CAR, TRUCK } vehicle_type;

// Define the states of vehicles
typedef enum { STOPPED, MOVING } vehicle_state;

// Create a struct to represent a vehicle
typedef struct {
    vehicle_type type;
    vehicle_state state;
    int length;
    int speed;
    int lane;
    int position;
} vehicle;

// Create an array to store the vehicles
vehicle vehicles[100];

// Initialize the simulation
void init_simulation() {
    // Set the random seed
    srand(time(NULL));

    // Create the vehicles
    for (int i = 0; i < 100; i++) {
        // Generate a random vehicle type
        vehicles[i].type = rand() % 2;

        // Generate a random vehicle length
        vehicles[i].length = rand() % 10 + 1;

        // Generate a random vehicle speed
        vehicles[i].speed = rand() % 10 + 1;

        // Generate a random vehicle lane
        vehicles[i].lane = rand() % NUM_LANES;

        // Set the vehicle's position to the start of the road
        vehicles[i].position = 0;

        // Set the vehicle's state to stopped
        vehicles[i].state = STOPPED;
    }
}

// Update the simulation
void update_simulation() {
    // Update the vehicles' positions
    for (int i = 0; i < 100; i++) {
        if (vehicles[i].state == MOVING) {
            vehicles[i].position += vehicles[i].speed;
        }
    }

    // Check for collisions
    for (int i = 0; i < 100; i++) {
        for (int j = i + 1; j < 100; j++) {
            if (vehicles[i].lane == vehicles[j].lane &&
                vehicles[i].position + vehicles[i].length > vehicles[j].position &&
                vehicles[i].position < vehicles[j].position + vehicles[j].length) {
                // Collision detected!
                vehicles[i].state = STOPPED;
                vehicles[j].state = STOPPED;
            }
        }
    }
}

// Draw the simulation
void draw_simulation() {
    // Clear the screen
    system("cls");

    // Draw the road
    for (int i = 0; i < ROAD_LENGTH; i++) {
        printf("-");
    }
    printf("\n");

    // Draw the vehicles
    for (int i = 0; i < 100; i++) {
        if (vehicles[i].state == MOVING) {
            printf("C");
        } else {
            printf("S");
        }
    }
    printf("\n");
}

// Main function
int main() {
    // Initialize the simulation
    init_simulation();

    // Update the simulation
    update_simulation();

    // Draw the simulation
    draw_simulation();

    return 0;
}