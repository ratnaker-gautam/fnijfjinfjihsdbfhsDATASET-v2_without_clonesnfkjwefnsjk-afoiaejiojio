//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the road and traffic light states
#define ROAD_LENGTH 100
#define NUM_TRAFFIC_LIGHTS 3
#define TRAFFIC_LIGHT_STATES 3
#define GREEN 0
#define YELLOW 1
#define RED 2

// Define the car states
#define CAR_LENGTH 5
#define CAR_STATES 3
#define STOPPED 0
#define MOVING 1
#define CRASHED 2

// Define the simulation parameters
#define SIMULATION_TIME 1000
#define CAR_SPEED 5
#define TRAFFIC_LIGHT_DURATION 10

// Create the road
int road[ROAD_LENGTH];

// Create the traffic lights
int traffic_lights[NUM_TRAFFIC_LIGHTS];

// Create the cars
struct car {
  int position;
  int state;
};
struct car cars[100];

// Initialize the simulation
void init_simulation() {
  // Initialize the road
  for (int i = 0; i < ROAD_LENGTH; i++) {
    road[i] = 0;
  }

  // Initialize the traffic lights
  for (int i = 0; i < NUM_TRAFFIC_LIGHTS; i++) {
    traffic_lights[i] = GREEN;
  }

  // Initialize the cars
  for (int i = 0; i < 100; i++) {
    cars[i].position = rand() % ROAD_LENGTH;
    cars[i].state = STOPPED;
  }
}

// Update the simulation
void update_simulation() {
  // Update the traffic lights
  for (int i = 0; i < NUM_TRAFFIC_LIGHTS; i++) {
    traffic_lights[i] = (traffic_lights[i] + 1) % TRAFFIC_LIGHT_STATES;
  }

  // Update the cars
  for (int i = 0; i < 100; i++) {
    // If the car is stopped, check if it can move
    if (cars[i].state == STOPPED) {
      if (road[cars[i].position] == 0 && traffic_lights[cars[i].position / ROAD_LENGTH] == GREEN) {
        cars[i].state = MOVING;
      }
    }

    // If the car is moving, move it forward
    else if (cars[i].state == MOVING) {
      cars[i].position += CAR_SPEED;

      // Check if the car has reached the end of the road
      if (cars[i].position >= ROAD_LENGTH) {
        cars[i].state = STOPPED;
      }

      // Check if the car has crashed into another car
      for (int j = 0; j < 100; j++) {
        if (i != j && cars[i].position == cars[j].position) {
          cars[i].state = CRASHED;
          cars[j].state = CRASHED;
        }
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
    if (road[i] == 0) {
      printf(".");
    } else if (road[i] == 1) {
      printf("=");
    } else if (road[i] == 2) {
      printf("X");
    }
  }

  // Draw the traffic lights
  for (int i = 0; i < NUM_TRAFFIC_LIGHTS; i++) {
    if (traffic_lights[i] == GREEN) {
      printf("G");
    } else if (traffic_lights[i] == YELLOW) {
      printf("Y");
    } else if (traffic_lights[i] == RED) {
      printf("R");
    }
  }

  // Draw the cars
  for (int i = 0; i < 100; i++) {
    if (cars[i].state == STOPPED) {
      printf("S");
    } else if (cars[i].state == MOVING) {
      printf("M");
    } else if (cars[i].state == CRASHED) {
      printf("C");
    }
  }

  // Print a newline
  printf("\n");
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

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