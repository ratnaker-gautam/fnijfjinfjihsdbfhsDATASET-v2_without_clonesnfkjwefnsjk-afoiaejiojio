//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the road
#define ROAD_LENGTH 100
#define ROAD_WIDTH 10

// Define the cars
#define NUM_CARS 10
#define CAR_LENGTH 5
#define CAR_WIDTH 2

// Define the traffic light
#define TRAFFIC_LIGHT_DURATION 10

// Define the simulation parameters
#define TIME_STEP 1
#define SIMULATION_TIME 1000

// Create the road
int road[ROAD_LENGTH][ROAD_WIDTH];

// Create the cars
struct car {
  int x;
  int y;
  int speed;
};

struct car cars[NUM_CARS];

// Create the traffic light
int traffic_light = 0;

// Initialize the simulation
void init_simulation() {
  // Initialize the road
  for (int i = 0; i < ROAD_LENGTH; i++) {
    for (int j = 0; j < ROAD_WIDTH; j++) {
      road[i][j] = 0;
    }
  }

  // Initialize the cars
  for (int i = 0; i < NUM_CARS; i++) {
    cars[i].x = rand() % ROAD_LENGTH;
    cars[i].y = rand() % ROAD_WIDTH;
    cars[i].speed = rand() % 10;
  }

  // Initialize the traffic light
  traffic_light = 0;
}

// Update the simulation
void update_simulation() {
  // Update the traffic light
  traffic_light++;
  if (traffic_light > TRAFFIC_LIGHT_DURATION) {
    traffic_light = 0;
  }

  // Update the cars
  for (int i = 0; i < NUM_CARS; i++) {
    // Check if the car is at the end of the road
    if (cars[i].x + CAR_LENGTH >= ROAD_LENGTH) {
      cars[i].x = 0;
    }

    // Check if the car is at a traffic light
    if (cars[i].x >= ROAD_LENGTH / 2 && cars[i].x < ROAD_LENGTH / 2 + TRAFFIC_LIGHT_DURATION && traffic_light == 0) {
      cars[i].speed = 0;
    } else {
      cars[i].speed = rand() % 10;
    }

    // Update the car's position
    cars[i].x += cars[i].speed;
  }
}

// Draw the simulation
void draw_simulation() {
  // Clear the screen
  system("clear");

  // Draw the road
  for (int i = 0; i < ROAD_LENGTH; i++) {
    for (int j = 0; j < ROAD_WIDTH; j++) {
      if (road[i][j] == 0) {
        printf(" ");
      } else {
        printf("#");
      }
    }
    printf("\n");
  }

  // Draw the cars
  for (int i = 0; i < NUM_CARS; i++) {
    for (int j = 0; j < CAR_LENGTH; j++) {
      for (int k = 0; k < CAR_WIDTH; k++) {
        road[cars[i].x + j][cars[i].y + k] = 1;
      }
    }
  }
}

// Main function
int main() {
  // Initialize the simulation
  init_simulation();

  // Run the simulation
  for (int i = 0; i < SIMULATION_TIME; i++) {
    // Update the simulation
    update_simulation();

    // Draw the simulation
    draw_simulation();
  }

  return 0;
}