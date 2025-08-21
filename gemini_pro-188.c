//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VEHICLES 100
#define MAX_SPEED 10
#define MAX_LANES 3

typedef struct {
  int id;
  int lane;
  int speed;
} vehicle;

typedef struct {
  int num_vehicles;
  vehicle vehicles[MAX_VEHICLES];
} lane;

typedef struct {
  int num_lanes;
  lane lanes[MAX_LANES];
} traffic_system;

// Initialize the traffic system
void init_traffic_system(traffic_system *system) {
  // Set the number of lanes
  system->num_lanes = 3;

  // Initialize each lane
  for (int i = 0; i < system->num_lanes; i++) {
    system->lanes[i].num_vehicles = 0;
  }
}

// Generate a random vehicle
vehicle generate_random_vehicle() {
  vehicle v;

  // Generate a random ID
  v.id = rand() % 100;

  // Generate a random lane
  v.lane = rand() % MAX_LANES;

  // Generate a random speed
  v.speed = rand() % MAX_SPEED;

  return v;
}

// Add a vehicle to the traffic system
void add_vehicle_to_system(traffic_system *system, vehicle v) {
  // Add the vehicle to the appropriate lane
  system->lanes[v.lane].vehicles[system->lanes[v.lane].num_vehicles] = v;

  // Increment the number of vehicles in the lane
  system->lanes[v.lane].num_vehicles++;
}

// Update the traffic system
void update_traffic_system(traffic_system *system) {
  // Update each lane
  for (int i = 0; i < system->num_lanes; i++) {
    // Update each vehicle in the lane
    for (int j = 0; j < system->lanes[i].num_vehicles; j++) {
      // Update the vehicle's speed
      system->lanes[i].vehicles[j].speed += rand() % 3 - 1;

      // Update the vehicle's position
      system->lanes[i].vehicles[j].lane += rand() % 3 - 1;

      // Wrap the vehicle around if it goes off the road
      if (system->lanes[i].vehicles[j].lane < 0) {
        system->lanes[i].vehicles[j].lane = MAX_LANES - 1;
      } else if (system->lanes[i].vehicles[j].lane >= MAX_LANES) {
        system->lanes[i].vehicles[j].lane = 0;
      }
    }
  }
}

// Print the traffic system
void print_traffic_system(traffic_system *system) {
  // Print each lane
  for (int i = 0; i < system->num_lanes; i++) {
    // Print each vehicle in the lane
    for (int j = 0; j < system->lanes[i].num_vehicles; j++) {
      printf("Vehicle %d: lane %d, speed %d\n", system->lanes[i].vehicles[j].id, system->lanes[i].vehicles[j].lane, system->lanes[i].vehicles[j].speed);
    }
  }
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Initialize the traffic system
  traffic_system system;
  init_traffic_system(&system);

  // Generate 100 random vehicles and add them to the traffic system
  for (int i = 0; i < MAX_VEHICLES; i++) {
    vehicle v = generate_random_vehicle();
    add_vehicle_to_system(&system, v);
  }

  // Update the traffic system 100 times
  for (int i = 0; i < 100; i++) {
    update_traffic_system(&system);
  }

  // Print the traffic system
  print_traffic_system(&system);

  return 0;
}