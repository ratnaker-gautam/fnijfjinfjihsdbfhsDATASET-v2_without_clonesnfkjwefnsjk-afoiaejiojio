//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the road parameters
#define ROAD_LENGTH 1000 // in meters
#define NUM_LANES 3
#define LANE_WIDTH 3.5  // in meters
#define SPEED_LIMIT 50   // in km/h

// Define the vehicle parameters
#define MAX_VEHICLES 1000
#define MIN_SPEED 20    // in km/h
#define MAX_SPEED 100   // in km/h
#define MIN_GAP 2       // in meters
#define MAX_GAP 10      // in meters

// Define the simulation parameters
#define NUM_TIME_STEPS 1000
#define TIME_STEP 1     // in seconds

// Create a struct to represent a vehicle
typedef struct {
    int id;              // Vehicle ID
    double x;             // Position on the road (in meters)
    double v;             // Velocity (in km/h)
    double desired_v;     // Desired velocity (in km/h)
    double gap;           // Gap to the vehicle in front (in meters)
    int lane;            // Lane number (1-based)
} vehicle;

// Create an array of vehicles
vehicle vehicles[MAX_VEHICLES];

// Initialize the simulation
void init_simulation() {
    for (int i = 0; i < MAX_VEHICLES; i++) {
        vehicles[i].id = i;
        vehicles[i].x = 0;
        vehicles[i].v = 0;
        vehicles[i].desired_v = SPEED_LIMIT;
        vehicles[i].gap = MAX_GAP;
        vehicles[i].lane = 1;
    }
}

// Update the simulation
void update_simulation() {
    for (int i = 0; i < MAX_VEHICLES; i++) {
        // Update the vehicle's position
        vehicles[i].x += vehicles[i].v * TIME_STEP / 3600.0;

        // Update the vehicle's velocity
        vehicles[i].v = (1 - exp(-TIME_STEP / 2.0)) * (vehicles[i].desired_v - vehicles[i].v);

        // Update the vehicle's gap
        if (i > 0) {
            vehicles[i].gap = vehicles[i].x - vehicles[i-1].x;
        } else {
            vehicles[i].gap = MAX_GAP;
        }

        // Update the vehicle's lane
        if (vehicles[i].gap < MIN_GAP) {
            if (vehicles[i].lane < NUM_LANES) {
                vehicles[i].lane++;
            }
        } else if (vehicles[i].gap > MAX_GAP) {
            if (vehicles[i].lane > 1) {
                vehicles[i].lane--;
            }
        }
    }
}

// Print the simulation results
void print_results() {
    for (int i = 0; i < MAX_VEHICLES; i++) {
        printf("Vehicle %d: x = %f, v = %f, gap = %f, lane = %d\n", vehicles[i].id, vehicles[i].x, vehicles[i].v, vehicles[i].gap, vehicles[i].lane);
    }
}

// Main function
int main() {
    // Initialize the simulation
    init_simulation();

    // Update the simulation
    for (int i = 0; i < NUM_TIME_STEPS; i++) {
        update_simulation();
    }

    // Print the simulation results
    print_results();

    return 0;
}