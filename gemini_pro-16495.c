//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: modular
#include <stdlib.h>
#include <stdio.h>

// Define the road
#define ROAD_LENGTH 100
#define ROAD_WIDTH 10

// Define the cars
#define NUM_CARS 10
#define CAR_LENGTH 5
#define CAR_WIDTH 2

// Define the traffic light
#define TRAFFIC_LIGHT_STATE_RED 0
#define TRAFFIC_LIGHT_STATE_YELLOW 1
#define TRAFFIC_LIGHT_STATE_GREEN 2

// Define the simulation parameters
#define SIMULATION_TIME 100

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
int traffic_light_state = TRAFFIC_LIGHT_STATE_RED;

// Initialize the simulation
void initialize_simulation() {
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
  traffic_light_state = TRAFFIC_LIGHT_STATE_RED;
}

// Update the simulation
void update_simulation() {
  // Update the cars
  for (int i = 0; i < NUM_CARS; i++) {
    // Check if the car is at the end of the road
    if (cars[i].x + CAR_LENGTH >= ROAD_LENGTH) {
      // Wrap the car around to the beginning of the road
      cars[i].x = 0;
    }

    // Check if the car is at the traffic light
    if (cars[i].x >= 50 && cars[i].x <= 55) {
      // Check if the traffic light is red
      if (traffic_light_state == TRAFFIC_LIGHT_STATE_RED) {
        // Stop the car
        cars[i].speed = 0;
      }
    }

    // Update the car's position
    cars[i].x += cars[i].speed;
  }

  // Update the traffic light
  if (traffic_light_state == TRAFFIC_LIGHT_STATE_RED) {
    // Change the traffic light to yellow
    traffic_light_state = TRAFFIC_LIGHT_STATE_YELLOW;
  } else if (traffic_light_state == TRAFFIC_LIGHT_STATE_YELLOW) {
    // Change the traffic light to green
    traffic_light_state = TRAFFIC_LIGHT_STATE_GREEN;
  } else if (traffic_light_state == TRAFFIC_LIGHT_STATE_GREEN) {
    // Change the traffic light to red
    traffic_light_state = TRAFFIC_LIGHT_STATE_RED;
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
      } else if (road[i][j] == 1) {
        printf("#");
      }
    }
    printf("\n");
  }

  // Draw the cars
  for (int i = 0; i < NUM_CARS; i++) {
    for (int j = cars[i].x; j < cars[i].x + CAR_LENGTH; j++) {
      for (int k = cars[i].y; k < cars[i].y + CAR_WIDTH; k++) {
        road[j][k] = 1;
      }
    }
  }

  // Draw the traffic light
  if (traffic_light_state == TRAFFIC_LIGHT_STATE_RED) {
    printf("RED\n");
  } else if (traffic_light_state == TRAFFIC_LIGHT_STATE_YELLOW) {
    printf("YELLOW\n");
  } else if (traffic_light_state == TRAFFIC_LIGHT_STATE_GREEN) {
    printf("GREEN\n");
  }
}

// Main function
int main() {
  // Initialize the simulation
  initialize_simulation();

  // Run the simulation
  for (int i = 0; i < SIMULATION_TIME; i++) {
    // Update the simulation
    update_simulation();

    // Draw the simulation
    draw_simulation();
  }

  return 0;
}