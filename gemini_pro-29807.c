//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the road layout
#define ROAD_LENGTH 1000
#define NUM_LANES 3

// Define the car types
#define CAR_TYPE_REGULAR 0
#define CAR_TYPE_TRUCK 1
#define CAR_TYPE_BUS 2

// Define the car states
#define CAR_STATE_STOPPED 0
#define CAR_STATE_MOVING 1

// Define the traffic light states
#define TRAFFIC_LIGHT_STATE_RED 0
#define TRAFFIC_LIGHT_STATE_YELLOW 1
#define TRAFFIC_LIGHT_STATE_GREEN 2

// Define the simulation parameters
#define SIMULATION_TIME 1000

// Define the data structures
typedef struct car {
  int type;
  int state;
  int lane;
  int position;
  int speed;
} car;

typedef struct traffic_light {
  int state;
  int time_remaining;
} traffic_light;

// Define the global variables
car cars[100];
traffic_light traffic_lights[10];

// Initialize the simulation
void init_simulation() {
  // Initialize the cars
  for (int i = 0; i < 100; i++) {
    cars[i].type = rand() % 3;
    cars[i].state = CAR_STATE_STOPPED;
    cars[i].lane = rand() % NUM_LANES;
    cars[i].position = rand() % ROAD_LENGTH;
    cars[i].speed = rand() % 100;
  }

  // Initialize the traffic lights
  for (int i = 0; i < 10; i++) {
    traffic_lights[i].state = TRAFFIC_LIGHT_STATE_RED;
    traffic_lights[i].time_remaining = rand() % 100;
  }
}

// Update the simulation
void update_simulation() {
  // Update the cars
  for (int i = 0; i < 100; i++) {
    // If the car is stopped, check if it can start moving
    if (cars[i].state == CAR_STATE_STOPPED) {
      if (traffic_lights[cars[i].lane].state == TRAFFIC_LIGHT_STATE_GREEN) {
        cars[i].state = CAR_STATE_MOVING;
      }
    }

    // If the car is moving, update its position
    if (cars[i].state == CAR_STATE_MOVING) {
      cars[i].position += cars[i].speed;

      // If the car has reached the end of the road, wrap it around to the beginning
      if (cars[i].position >= ROAD_LENGTH) {
        cars[i].position = 0;
      }
    }
  }

  // Update the traffic lights
  for (int i = 0; i < 10; i++) {
    // If the traffic light is red, decrement the time remaining
    if (traffic_lights[i].state == TRAFFIC_LIGHT_STATE_RED) {
      traffic_lights[i].time_remaining--;

      // If the time remaining reaches 0, change the traffic light to yellow
      if (traffic_lights[i].time_remaining == 0) {
        traffic_lights[i].state = TRAFFIC_LIGHT_STATE_YELLOW;
        traffic_lights[i].time_remaining = 5;
      }
    }

    // If the traffic light is yellow, decrement the time remaining
    if (traffic_lights[i].state == TRAFFIC_LIGHT_STATE_YELLOW) {
      traffic_lights[i].time_remaining--;

      // If the time remaining reaches 0, change the traffic light to green
      if (traffic_lights[i].time_remaining == 0) {
        traffic_lights[i].state = TRAFFIC_LIGHT_STATE_GREEN;
        traffic_lights[i].time_remaining = 50;
      }
    }

    // If the traffic light is green, decrement the time remaining
    if (traffic_lights[i].state == TRAFFIC_LIGHT_STATE_GREEN) {
      traffic_lights[i].time_remaining--;

      // If the time remaining reaches 0, change the traffic light to red
      if (traffic_lights[i].time_remaining == 0) {
        traffic_lights[i].state = TRAFFIC_LIGHT_STATE_RED;
        traffic_lights[i].time_remaining = 50;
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

  // Draw the cars
  for (int i = 0; i < 100; i++) {
    if (cars[i].state == CAR_STATE_MOVING) {
      printf("o");
    } else {
      printf("x");
    }
  }

  // Draw the traffic lights
  for (int i = 0; i < 10; i++) {
    if (traffic_lights[i].state == TRAFFIC_LIGHT_STATE_RED) {
      printf("r");
    } else if (traffic_lights[i].state == TRAFFIC_LIGHT_STATE_YELLOW) {
      printf("y");
    } else if (traffic_lights[i].state == TRAFFIC_LIGHT_STATE_GREEN) {
      printf("g");
    }
  }
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the simulation
  init_simulation();

  // Run the simulation for the specified amount of time
  for (int i = 0; i < SIMULATION_TIME; i++) {
    // Update the simulation
    update_simulation();

    // Draw the simulation
    draw_simulation();
  }

  return 0;
}