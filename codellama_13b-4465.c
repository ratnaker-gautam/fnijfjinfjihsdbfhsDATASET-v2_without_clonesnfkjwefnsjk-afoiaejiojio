//Code Llama-13B DATASET v1.0 Category: Traffic Flow Simulation ; Style: calm
// Traffic Flow Simulation in C
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

// Define constants
#define MAX_VEHICLES 100
#define MAX_LANES 4
#define TIME_STEP 10 // seconds

// Define structure for vehicle data
typedef struct {
  int id;
  int lane;
  int speed;
} vehicle_t;

// Define structure for traffic light data
typedef struct {
  int lane;
  bool state; // true = green, false = red
} traffic_light_t;

// Function to simulate traffic light
void simulate_traffic_light(traffic_light_t *traffic_light) {
  if (traffic_light->state) {
    traffic_light->state = false;
  } else {
    traffic_light->state = true;
  }
}

// Function to simulate vehicle movement
void simulate_vehicle(vehicle_t *vehicle) {
  if (vehicle->speed > 0) {
    vehicle->speed -= 1;
  }
  if (vehicle->speed == 0) {
    vehicle->lane += 1;
  }
}

// Main function
int main() {
  // Initialize variables
  int n_vehicles = 10;
  int n_lanes = 4;
  int n_time_steps = 100;
  vehicle_t vehicles[MAX_VEHICLES];
  traffic_light_t traffic_light;

  // Initialize traffic light
  traffic_light.lane = 0;
  traffic_light.state = true;

  // Initialize vehicles
  for (int i = 0; i < n_vehicles; i++) {
    vehicles[i].id = i;
    vehicles[i].lane = 0;
    vehicles[i].speed = 5;
  }

  // Simulate traffic flow
  for (int t = 0; t < n_time_steps; t++) {
    // Simulate traffic light
    simulate_traffic_light(&traffic_light);

    // Simulate vehicle movement
    for (int i = 0; i < n_vehicles; i++) {
      simulate_vehicle(&vehicles[i]);
    }
  }

  // Print final state
  for (int i = 0; i < n_vehicles; i++) {
    printf("Vehicle %d: lane %d, speed %d\n", vehicles[i].id, vehicles[i].lane, vehicles[i].speed);
  }
  printf("Traffic light: lane %d, state %s\n", traffic_light.lane, traffic_light.state ? "green" : "red");

  return 0;
}