//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the constants
#define NUM_LANES 3
#define NUM_CARS 100
#define MAX_SPEED 10
#define MIN_SPEED 5
#define LANE_WIDTH 1
#define CAR_LENGTH 2
#define TIME_STEP 1

// Define the data structures
typedef struct car {
  int lane;
  int position;
  int speed;
} car;

typedef struct lane {
  car cars[NUM_CARS];
  int num_cars;
} lane;

// Define the functions
void init_traffic_flow(lane lanes[NUM_LANES], car cars[NUM_CARS]);
void update_traffic_flow(lane lanes[NUM_LANES], car cars[NUM_CARS]);
void print_traffic_flow(lane lanes[NUM_LANES], car cars[NUM_CARS]);

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the traffic flow
  lane lanes[NUM_LANES];
  car cars[NUM_CARS];
  init_traffic_flow(lanes, cars);

  // Update the traffic flow
  for (int i = 0; i < 100; i++) {
    update_traffic_flow(lanes, cars);
  }

  // Print the traffic flow
  print_traffic_flow(lanes, cars);

  return 0;
}

// Initialize the traffic flow
void init_traffic_flow(lane lanes[NUM_LANES], car cars[NUM_CARS]) {
  // Create the cars
  for (int i = 0; i < NUM_CARS; i++) {
    cars[i].lane = rand() % NUM_LANES;
    cars[i].position = rand() % (LANE_WIDTH * NUM_LANES);
    cars[i].speed = rand() % (MAX_SPEED - MIN_SPEED) + MIN_SPEED;
  }

  // Create the lanes
  for (int i = 0; i < NUM_LANES; i++) {
    lanes[i].num_cars = 0;
    for (int j = 0; j < NUM_CARS; j++) {
      if (cars[j].lane == i) {
        lanes[i].cars[lanes[i].num_cars++] = cars[j];
      }
    }
  }
}

// Update the traffic flow
void update_traffic_flow(lane lanes[NUM_LANES], car cars[NUM_CARS]) {
  // Move the cars
  for (int i = 0; i < NUM_CARS; i++) {
    cars[i].position += cars[i].speed * TIME_STEP;
  }

  // Check for collisions
  for (int i = 0; i < NUM_LANES; i++) {
    for (int j = 0; j < lanes[i].num_cars - 1; j++) {
      if (cars[j].position > cars[j+1].position && cars[j].position - cars[j+1].position < CAR_LENGTH) {
        // Collision!
        cars[j].speed = 0;
        cars[j+1].speed = 0;
      }
    }
  }

  // Update the lanes
  for (int i = 0; i < NUM_LANES; i++) {
    lanes[i].num_cars = 0;
    for (int j = 0; j < NUM_CARS; j++) {
      if (cars[j].lane == i) {
        lanes[i].cars[lanes[i].num_cars++] = cars[j];
      }
    }
  }
}

// Print the traffic flow
void print_traffic_flow(lane lanes[NUM_LANES], car cars[NUM_CARS]) {
  // Print the lanes
  for (int i = 0; i < NUM_LANES; i++) {
    for (int j = 0; j < lanes[i].num_cars; j++) {
      printf("Lane %d: Car %d at position %d\n", i, lanes[i].cars[j].lane, lanes[i].cars[j].position);
    }
  }
}