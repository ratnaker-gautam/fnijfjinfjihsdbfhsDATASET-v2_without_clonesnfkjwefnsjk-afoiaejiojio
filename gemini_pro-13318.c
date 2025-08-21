//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the road layout
#define ROAD_LENGTH 100
#define NUM_LANES 3

// Define the car properties
#define CAR_LENGTH 5
#define CAR_SPEED 10

// Define the simulation parameters
#define SIMULATION_TIME 1000

// Create a struct to represent a car
typedef struct {
  int position;
  int speed;
  int lane;
} Car;

// Create an array to store the cars
Car cars[100];

// Initialize the simulation
void init_simulation() {
  // Initialize the cars
  for (int i = 0; i < 100; i++) {
    cars[i].position = rand() % ROAD_LENGTH;
    cars[i].speed = CAR_SPEED;
    cars[i].lane = rand() % NUM_LANES;
  }
}

// Update the simulation
void update_simulation() {
  // Update the positions of the cars
  for (int i = 0; i < 100; i++) {
    cars[i].position += cars[i].speed;

    // Check if the car has reached the end of the road
    if (cars[i].position >= ROAD_LENGTH) {
      cars[i].position = 0;
    }
  }

  // Check for collisions
  for (int i = 0; i < 100; i++) {
    for (int j = i + 1; j < 100; j++) {
      // Check if the cars are in the same lane and if they are colliding
      if (cars[i].lane == cars[j].lane && cars[i].position == cars[j].position) {
        // If the cars are colliding, set their speeds to 0
        cars[i].speed = 0;
        cars[j].speed = 0;
      }
    }
  }
}

// Draw the simulation
void draw_simulation() {
  // Clear the screen
  system("clear");

  // Draw the road
  for (int i = 0; i < ROAD_LENGTH; i++) {
    printf("-");
  }
  printf("\n");

  // Draw the cars
  for (int i = 0; i < 100; i++) {
    for (int j = 0; j < cars[i].position; j++) {
      printf(" ");
    }
    printf("C");
  }
  printf("\n");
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