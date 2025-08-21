//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <math.h>

// Default simulation parameters
#define DEFAULT_ROAD_LENGTH 1000
#define DEFAULT_NUM_VEHICLES 100
#define DEFAULT_VEHICLE_LENGTH 5

// Structure to represent a vehicle
typedef struct {
  double x;                   // Position on the road (meters)
  double v;                   // Velocity (meters/second)
  double desired_v;          // Desired velocity (meters/second)
  double acceleration;     // Acceleration (meters/second^2)
} Vehicle;

// Initialize a vehicle
void init_vehicle(Vehicle *v) {
  v->x = 0;
  v->v = 0;
  v->desired_v = 0;
  v->acceleration = 0;
}

// Update the state of a vehicle
void update_vehicle(Vehicle *v, double dt) {
  // Update position
  v->x += v->v * dt;

  // Update velocity
  v->v += v->acceleration * dt;

  // Limit velocity to desired velocity
  if (v->v > v->desired_v) {
    v->v = v->desired_v;
  }
}

// Main simulation loop
void simulate() {
  // Initialize the road
  double road_length = DEFAULT_ROAD_LENGTH;

  // Initialize the vehicles
  int num_vehicles = DEFAULT_NUM_VEHICLES;
  Vehicle vehicles[num_vehicles];
  for (int i = 0; i < num_vehicles; i++) {
    init_vehicle(&vehicles[i]);
  }

  // Initialize the simulation time
  double t = 0;

  // Run the simulation until all vehicles have reached the end of the road
  while (true) {
    // Update the state of each vehicle
    for (int i = 0; i < num_vehicles; i++) {
      update_vehicle(&vehicles[i], 0.01);
    }

    // Check if any vehicles have reached the end of the road
    int num_reached_end = 0;
    for (int i = 0; i < num_vehicles; i++) {
      if (vehicles[i].x >= road_length) {
        num_reached_end += 1;
      }
    }

    // If all vehicles have reached the end of the road, then stop the simulation
    if (num_reached_end == num_vehicles) {
      break;
    }

    // Increment the simulation time
    t += 0.01;
  }

  // Print the results of the simulation
  for (int i = 0; i < num_vehicles; i++) {
    printf("Vehicle %d: x = %.2f, v = %.2f\n", i, vehicles[i].x, vehicles[i].v);
  }
}

// Entry point
int main() {
  simulate();
  return 0;
}