//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Road parameters
#define NUM_LANES 3
#define LANE_WIDTH 3.5
#define ROAD_LENGTH 1000

// Vehicle parameters
#define MAX_SPEED 10   // in m/s
#define MIN_SPEED 5   // in m/s
#define SAFE_DISTANCE 2 // in m

// Simulation parameters
#define NUM_VEHICLES 100
#define SIMULATION_TIME 3600 // in seconds

// Data structures
typedef struct {
    double x;  // position in meters
    double v;  // speed in meters per second
} Vehicle;

typedef struct {
    int num_vehicles;
    Vehicle vehicles[NUM_VEHICLES];
} Lane;

typedef struct {
    Lane lanes[NUM_LANES];
} Road;

// Function declarations
void initialize_road(Road *road);
void update_vehicles(Road *road, double dt);
void draw_road(Road *road);

// Main function
int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Initialize road
    Road road;
    initialize_road(&road);

    // Run simulation
    for (double t = 0; t < SIMULATION_TIME; t += 0.1) {
        // Update vehicles
        update_vehicles(&road, 0.1);

        // Draw road
        draw_road(&road);
    }

    return 0;
}

// Function definitions
void initialize_road(Road *road) {
    for (int i = 0; i < NUM_LANES; i++) {
        road->lanes[i].num_vehicles = 0;
        for (int j = 0; j < NUM_VEHICLES; j++) {
            road->lanes[i].vehicles[j].x = i * LANE_WIDTH + (rand() % (int)(ROAD_LENGTH - SAFE_DISTANCE)) + SAFE_DISTANCE;
            road->lanes[i].vehicles[j].v = MIN_SPEED + (rand() % (int)(MAX_SPEED - MIN_SPEED));
        }
    }
}

void update_vehicles(Road *road, double dt) {
    for (int i = 0; i < NUM_LANES; i++) {
        for (int j = 0; j < road->lanes[i].num_vehicles; j++) {
            // Check if vehicle is too close to the vehicle in front
            if (j > 0 && road->lanes[i].vehicles[j].x - road->lanes[i].vehicles[j - 1].x < SAFE_DISTANCE) {
                // Slow down if necessary
                road->lanes[i].vehicles[j].v = fmin(road->lanes[i].vehicles[j].v, road->lanes[i].vehicles[j - 1].v - SAFE_DISTANCE / dt);
            }

            // Update vehicle's position
            road->lanes[i].vehicles[j].x += road->lanes[i].vehicles[j].v * dt;

            // Check if vehicle has reached the end of the road
            if (road->lanes[i].vehicles[j].x > ROAD_LENGTH) {
                // Move vehicle to the beginning of the road
                road->lanes[i].vehicles[j].x -= ROAD_LENGTH;
            }
        }
    }
}

void draw_road(Road *road) {
    // Clear screen
    printf("\n");

    // Draw road
    for (int i = 0; i < NUM_LANES; i++) {
        for (int j = 0; j < road->lanes[i].num_vehicles; j++) {
            // Draw vehicle
            printf("x");
        }

        // Draw lane divider
        printf("|");
    }

    // Draw road boundary
    printf("=");
}