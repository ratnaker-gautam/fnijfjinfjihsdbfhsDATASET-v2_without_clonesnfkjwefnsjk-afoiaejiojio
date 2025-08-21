//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of vehicles in the simulation
#define MAX_VEHICLES 100

// Define the maximum number of lanes in the simulation
#define MAX_LANES 4

// Define the maximum speed of a vehicle in the simulation
#define MAX_SPEED 100

// Define the probability of a vehicle changing lanes in the simulation
#define LANE_CHANGE_PROBABILITY 0.1

// Define the length of the road in the simulation
#define ROAD_LENGTH 1000

// Define the number of time steps in the simulation
#define TIME_STEPS 100

// Define the data structure for a vehicle
typedef struct {
    int id;                 // The ID of the vehicle
    int lane;               // The lane the vehicle is in
    int speed;              // The speed of the vehicle
    int distance_to_next;   // The distance to the next vehicle in front
} vehicle;

// Define the data structure for the road
typedef struct {
    vehicle vehicles[MAX_VEHICLES];  // The array of vehicles on the road
    int num_vehicles;                 // The number of vehicles on the road
    int lanes[MAX_LANES];              // The array of lanes on the road
    int num_lanes;                    // The number of lanes on the road
} road;

// Initialize the road
void init_road(road *r) {
    // Set the number of vehicles to 0
    r->num_vehicles = 0;

    // Set the number of lanes to 3
    r->num_lanes = 3;

    // Set the lanes to be empty
    for (int i = 0; i < r->num_lanes; i++) {
        r->lanes[i] = 0;
    }
}

// Add a vehicle to the road
void add_vehicle(road *r, int lane, int speed) {
    // Check if the road is full
    if (r->num_vehicles == MAX_VEHICLES) {
        return;
    }

    // Add the vehicle to the road
    r->vehicles[r->num_vehicles].id = r->num_vehicles;
    r->vehicles[r->num_vehicles].lane = lane;
    r->vehicles[r->num_vehicles].speed = speed;
    r->vehicles[r->num_vehicles].distance_to_next = ROAD_LENGTH;
    r->num_vehicles++;
}

// Update the road
void update_road(road *r) {
    // Update the position of each vehicle
    for (int i = 0; i < r->num_vehicles; i++) {
        // Get the vehicle
        vehicle *v = &r->vehicles[i];

        // Update the vehicle's speed
        v->speed = v->speed + (rand() % 10) - 5;

        // Update the vehicle's position
        v->distance_to_next = v->distance_to_next - v->speed;

        // Check if the vehicle has reached the end of the road
        if (v->distance_to_next <= 0) {
            // Remove the vehicle from the road
            r->vehicles[i] = r->vehicles[r->num_vehicles - 1];
            r->num_vehicles--;
        }
    }

    // Update the lanes
    for (int i = 0; i < r->num_lanes; i++) {
        // Get the lane
        int lane = r->lanes[i];

        // Update the lane
        r->lanes[i] = 0;
        for (int j = 0; j < r->num_vehicles; j++) {
            // Get the vehicle
            vehicle *v = &r->vehicles[j];

            // Check if the vehicle is in the lane
            if (v->lane == lane) {
                // Add the vehicle to the lane
                r->lanes[i] |= (1 << v->id);
            }
        }
    }
}

// Print the road
void print_road(road *r) {
    // Print the header
    printf("Road:\n");

    // Print the lanes
    for (int i = 0; i < r->num_lanes; i++) {
        // Get the lane
        int lane = r->lanes[i];

        // Print the lane
        printf("Lane %d: ", i);
        for (int j = 0; j < 32; j++) {
            if (lane & (1 << j)) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }

    // Print the vehicles
    printf("Vehicles:\n");
    for (int i = 0; i < r->num_vehicles; i++) {
        // Get the vehicle
        vehicle *v = &r->vehicles[i];

        // Print the vehicle
        printf("Vehicle %d: lane %d, speed %d, distance to next %d\n", v->id, v->lane, v->speed, v->distance_to_next);
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the road
    road r;
    init_road(&r);

    // Add some vehicles to the road
    for (int i = 0; i < 10; i++) {
        add_vehicle(&r, rand() % r.num_lanes, rand() % MAX_SPEED);
    }

    // Update the road
    for (int i = 0; i < TIME_STEPS; i++) {
        update_road(&r);
    }

    // Print the road
    print_road(&r);

    return 0;
}