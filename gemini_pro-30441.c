//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the road network
#define NUM_ROADS 10
#define NUM_LANES 2
#define ROAD_LENGTH 100

// Define the vehicles
#define NUM_VEHICLES 100
#define MAX_SPEED 10

// Define the simulation parameters
#define SIM_TIME 100

// Create the road network
int road_network[NUM_ROADS][NUM_LANES][ROAD_LENGTH];

// Create the vehicles
struct vehicle {
    int id;
    int road;
    int lane;
    int position;
    int speed;
};

struct vehicle vehicles[NUM_VEHICLES];

// Initialize the simulation
void init_sim() {
    // Initialize the road network
    for (int i = 0; i < NUM_ROADS; i++) {
        for (int j = 0; j < NUM_LANES; j++) {
            for (int k = 0; k < ROAD_LENGTH; k++) {
                road_network[i][j][k] = 0;
            }
        }
    }

    // Initialize the vehicles
    for (int i = 0; i < NUM_VEHICLES; i++) {
        vehicles[i].id = i;
        vehicles[i].road = rand() % NUM_ROADS;
        vehicles[i].lane = rand() % NUM_LANES;
        vehicles[i].position = rand() % ROAD_LENGTH;
        vehicles[i].speed = rand() % MAX_SPEED;
    }
}

// Update the simulation
void update_sim() {
    // Update the vehicles
    for (int i = 0; i < NUM_VEHICLES; i++) {
        // Check if the vehicle is at the end of the road
        if (vehicles[i].position == ROAD_LENGTH - 1) {
            // Move the vehicle to the next road
            vehicles[i].road = (vehicles[i].road + 1) % NUM_ROADS;
            vehicles[i].position = 0;
        }

        // Check if the vehicle is in the same lane as another vehicle
        for (int j = 0; j < NUM_VEHICLES; j++) {
            if (i != j && vehicles[i].road == vehicles[j].road && vehicles[i].lane == vehicles[j].lane && vehicles[i].position == vehicles[j].position) {
                // Slow down the vehicle
                vehicles[i].speed = vehicles[i].speed / 2;
            }
        }

        // Update the vehicle's position
        vehicles[i].position += vehicles[i].speed;
    }
}

// Print the simulation
void print_sim() {
    // Print the road network
    for (int i = 0; i < NUM_ROADS; i++) {
        for (int j = 0; j < NUM_LANES; j++) {
            for (int k = 0; k < ROAD_LENGTH; k++) {
                printf("%d", road_network[i][j][k]);
            }
            printf("\n");
        }
        printf("\n");
    }

    // Print the vehicles
    for (int i = 0; i < NUM_VEHICLES; i++) {
        printf("Vehicle %d: road %d, lane %d, position %d, speed %d\n", vehicles[i].id, vehicles[i].road, vehicles[i].lane, vehicles[i].position, vehicles[i].speed);
    }
}

// Main function
int main() {
    // Initialize the simulation
    init_sim();

    // Update the simulation
    for (int i = 0; i < SIM_TIME; i++) {
        update_sim();
    }

    // Print the simulation
    print_sim();

    return 0;
}