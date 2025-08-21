//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the road
#define ROAD_LENGTH 100
#define NUM_LANES 3

// Define the cars
#define NUM_CARS 100

// Define the traffic light states
#define GREEN 1
#define YELLOW 2
#define RED 3

// Define the car states
#define STOPPED 0
#define MOVING 1

// Create the road
int road[ROAD_LENGTH][NUM_LANES];

// Create the cars
struct car {
  int x;
  int y;
  int speed;
  int state;
};

struct car cars[NUM_CARS];

// Create the traffic light
int traffic_light = GREEN;

// Initialize the simulation
void init_simulation() {
  // Initialize the road
  for (int i = 0; i < ROAD_LENGTH; i++) {
    for (int j = 0; j < NUM_LANES; j++) {
      road[i][j] = 0;
    }
  }

  // Initialize the cars
  for (int i = 0; i < NUM_CARS; i++) {
    cars[i].x = rand() % ROAD_LENGTH;
    cars[i].y = rand() % NUM_LANES;
    cars[i].speed = rand() % 10;
    cars[i].state = STOPPED;
  }

  // Initialize the traffic light
  traffic_light = GREEN;
}

// Update the simulation
void update_simulation() {
  // Update the cars
  for (int i = 0; i < NUM_CARS; i++) {
    // If the car is stopped, check if it can move
    if (cars[i].state == STOPPED) {
      if (road[cars[i].x][cars[i].y] == 0) {
        cars[i].state = MOVING;
      }
    }

    // If the car is moving, move it
    if (cars[i].state == MOVING) {
      cars[i].x += cars[i].speed;

      // If the car has reached the end of the road, wrap it around
      if (cars[i].x >= ROAD_LENGTH) {
        cars[i].x = 0;
      }

      // Check if the car has hit another car
      for (int j = 0; j < NUM_CARS; j++) {
        if (i != j && cars[i].x == cars[j].x && cars[i].y == cars[j].y) {
          cars[i].state = STOPPED;
          cars[j].state = STOPPED;
        }
      }
    }
  }

  // Update the traffic light
  if (traffic_light == GREEN) {
    traffic_light = YELLOW;
  } else if (traffic_light == YELLOW) {
    traffic_light = RED;
  } else if (traffic_light == RED) {
    traffic_light = GREEN;
  }
}

// Draw the simulation
void draw_simulation() {
  // Clear the screen
  system("clear");

  // Draw the road
  for (int i = 0; i < ROAD_LENGTH; i++) {
    for (int j = 0; j < NUM_LANES; j++) {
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
    printf("C");
  }

  // Draw the traffic light
  if (traffic_light == GREEN) {
    printf("G");
  } else if (traffic_light == YELLOW) {
    printf("Y");
  } else if (traffic_light == RED) {
    printf("R");
  }

  // Print the simulation state
  printf("\n");
  printf("Time: %d\n", time);
  printf("Number of cars: %d\n", NUM_CARS);
  printf("Traffic light: %d\n", traffic_light);
}

// Main function
int main() {
  // Initialize the simulation
  init_simulation();

  // Run the simulation
  while (1) {
    // Update the simulation
    update_simulation();

    // Draw the simulation
    draw_simulation();
  }

  return 0;
}