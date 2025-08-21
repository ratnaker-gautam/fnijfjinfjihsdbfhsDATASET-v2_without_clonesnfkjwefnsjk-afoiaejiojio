//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the road network
#define NUM_ROADS 10
#define ROAD_LENGTH 1000
#define MAX_SPEED 100

// Define the vehicles
#define NUM_VEHICLES 100

// Define the simulation parameters
#define SIMULATION_TIME 3600

// Create the road network
struct Road {
    int length;
    int max_speed;
    int num_vehicles;
    struct Vehicle *vehicles[NUM_VEHICLES];
};

struct Road roads[NUM_ROADS];

// Create the vehicles
struct Vehicle {
    int speed;
    int position;
    struct Road *road;
};

struct Vehicle vehicles[NUM_VEHICLES];

// Initialize the simulation
void init_simulation() {
    // Initialize the roads
    for (int i = 0; i < NUM_ROADS; i++) {
        roads[i].length = ROAD_LENGTH;
        roads[i].max_speed = MAX_SPEED;
        roads[i].num_vehicles = 0;
        for (int j = 0; j < NUM_VEHICLES; j++) {
            roads[i].vehicles[j] = NULL;
        }
    }

    // Initialize the vehicles
    for (int i = 0; i < NUM_VEHICLES; i++) {
        vehicles[i].speed = rand() % MAX_SPEED;
        vehicles[i].position = rand() % ROAD_LENGTH;
        vehicles[i].road = &roads[rand() % NUM_ROADS];
    }
}

// Update the simulation
void update_simulation() {
    // Update the vehicles
    for (int i = 0; i < NUM_VEHICLES; i++) {
        // Update the vehicle's position
        vehicles[i].position += vehicles[i].speed;

        // Check if the vehicle has reached the end of the road
        if (vehicles[i].position >= vehicles[i].road->length) {
            // Move the vehicle to the beginning of the road
            vehicles[i].position = 0;
        }

        // Check if the vehicle is too close to the vehicle in front of it
        if (i > 0 && vehicles[i].position < vehicles[i - 1].position) {
            // Slow down the vehicle
            vehicles[i].speed = (vehicles[i].speed * 3) / 4;
        }
    }
}

// Draw the simulation
void draw_simulation() {
    // Clear the screen
    system("clear");

    // Draw the roads
    for (int i = 0; i < NUM_ROADS; i++) {
        printf("Road %d:\n", i);
        for (int j = 0; j < roads[i].num_vehicles; j++) {
            printf("    Vehicle %d: %d\n", j, roads[i].vehicles[j]->position);
        }
    }
}

// Main function
int main() {
    // Initialize the simulation
    init_simulation();

    // Update the simulation
    for (int i = 0; i < SIMULATION_TIME; i++) {
        update_simulation();
    }

    // Draw the simulation
    draw_simulation();

    return 0;
}