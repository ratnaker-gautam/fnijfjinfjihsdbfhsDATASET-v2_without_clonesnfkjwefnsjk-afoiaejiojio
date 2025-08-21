//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the road as a 2D array of cells
#define ROAD_WIDTH 10
#define ROAD_LENGTH 100
int road[ROAD_WIDTH][ROAD_LENGTH];

// Define the types of vehicles
#define CAR 0
#define TRUCK 1

// Define the speeds of the vehicles
#define CAR_SPEED 1
#define TRUCK_SPEED 2

// Define the probabilities of a vehicle turning left, right, or going straight
#define LEFT_TURN_PROBABILITY 0.1
#define RIGHT_TURN_PROBABILITY 0.1
#define STRAIGHT_PROBABILITY (1 - LEFT_TURN_PROBABILITY - RIGHT_TURN_PROBABILITY)

// Initialize the road
void init_road() {
  for (int i = 0; i < ROAD_WIDTH; i++) {
    for (int j = 0; j < ROAD_LENGTH; j++) {
      road[i][j] = 0;
    }
  }
}

// Generate a random vehicle
struct vehicle {
  int type;  // 0 = car, 1 = truck
  int speed; // 1 or 2
  int lane;  // 0 to 9
  int position;  // 0 to 99
  int next_position;  // 0 to 99
};

struct vehicle generate_vehicle() {
  struct vehicle vehicle;
  vehicle.type = rand() % 2;
  vehicle.speed = vehicle.type == CAR ? CAR_SPEED : TRUCK_SPEED;
  vehicle.lane = rand() % ROAD_WIDTH;
  vehicle.position = rand() % ROAD_LENGTH;
  vehicle.next_position = vehicle.position + vehicle.speed;
  return vehicle;
}

// Update the road with the new vehicle
void update_road(struct vehicle vehicle) {
  road[vehicle.lane][vehicle.position] = 0;
  road[vehicle.lane][vehicle.next_position] = vehicle.type + 1;
}

// Move all vehicles forward one space
void move_vehicles() {
  for (int i = 0; i < ROAD_WIDTH; i++) {
    for (int j = 0; j < ROAD_LENGTH; j++) {
      if (road[i][j] > 0) {
        road[i][j - 1] = road[i][j];
      }
    }
  }
}

// Check for collisions
int check_collisions() {
  for (int i = 0; i < ROAD_WIDTH; i++) {
    for (int j = 0; j < ROAD_LENGTH; j++) {
      if (road[i][j] > 0) {
        if (road[i][j] == road[i][j + 1]) {
          return 1;
        }
      }
    }
  }
  return 0;
}

// Print the road
void print_road() {
  for (int i = 0; i < ROAD_WIDTH; i++) {
    for (int j = 0; j < ROAD_LENGTH; j++) {
      printf("%d", road[i][j]);
    }
    printf("\n");
  }
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the road
  init_road();

  // Generate a random number of vehicles
  int num_vehicles = rand() % 10;

  // Generate the vehicles
  struct vehicle vehicles[num_vehicles];
  for (int i = 0; i < num_vehicles; i++) {
    vehicles[i] = generate_vehicle();
  }

  // Update the road with the vehicles
  for (int i = 0; i < num_vehicles; i++) {
    update_road(vehicles[i]);
  }

  // Move the vehicles forward one space
  move_vehicles();

  // Check for collisions
  int collision = check_collisions();

  // Print the road
  print_road();

  return 0;
}