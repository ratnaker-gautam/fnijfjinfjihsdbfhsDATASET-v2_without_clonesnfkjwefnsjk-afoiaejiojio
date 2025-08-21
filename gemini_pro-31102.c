//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the traffic light states
#define RED 0
#define YELLOW 1
#define GREEN 2

// Define the car states
#define STOPPED 0
#define MOVING 1

// Define the road segment states
#define EMPTY 0
#define OCCUPIED 1

// Define the simulation parameters
#define NUM_CARS 10
#define NUM_ROAD_SEGMENTS 10
#define MAX_SPEED 10

// Create the traffic light
int traffic_light = RED;

// Create the cars
struct car {
  int state;
  int speed;
  int position;
};

struct car cars[NUM_CARS];

// Create the road segments
int road_segments[NUM_ROAD_SEGMENTS];

// Initialize the simulation
void initialize() {
  // Initialize the traffic light
  traffic_light = RED;

  // Initialize the cars
  for (int i = 0; i < NUM_CARS; i++) {
    cars[i].state = STOPPED;
    cars[i].speed = 0;
    cars[i].position = 0;
  }

  // Initialize the road segments
  for (int i = 0; i < NUM_ROAD_SEGMENTS; i++) {
    road_segments[i] = EMPTY;
  }
}

// Update the simulation
void update() {
  // Update the traffic light
  switch (traffic_light) {
    case RED:
      if (rand() % 100 < 5) {
        traffic_light = YELLOW;
      }
      break;
    case YELLOW:
      if (rand() % 100 < 5) {
        traffic_light = GREEN;
      }
      break;
    case GREEN:
      if (rand() % 100 < 5) {
        traffic_light = RED;
      }
      break;
  }

  // Update the cars
  for (int i = 0; i < NUM_CARS; i++) {
    // Update the car's state
    switch (cars[i].state) {
      case STOPPED:
        if (traffic_light == GREEN && road_segments[cars[i].position] == EMPTY) {
          cars[i].state = MOVING;
        }
        break;
      case MOVING:
        if (road_segments[cars[i].position + 1] == OCCUPIED) {
          cars[i].state = STOPPED;
        } else {
          cars[i].speed = rand() % MAX_SPEED;
          cars[i].position += cars[i].speed;
        }
        break;
    }

    // Update the road segments
    if (cars[i].state == MOVING) {
      road_segments[cars[i].position] = OCCUPIED;
      road_segments[cars[i].position - cars[i].speed] = EMPTY;
    }
  }
}

// Draw the simulation
void draw() {
  // Draw the traffic light
  switch (traffic_light) {
    case RED:
      printf("RED\n");
      break;
    case YELLOW:
      printf("YELLOW\n");
      break;
    case GREEN:
      printf("GREEN\n");
      break;
  }

  // Draw the cars
  for (int i = 0; i < NUM_CARS; i++) {
    printf("Car %d: ", i);
    switch (cars[i].state) {
      case STOPPED:
        printf("STOPPED\n");
        break;
      case MOVING:
        printf("MOVING\n");
        break;
    }
  }

  // Draw the road segments
  for (int i = 0; i < NUM_ROAD_SEGMENTS; i++) {
    printf("Road segment %d: ", i);
    switch (road_segments[i]) {
      case EMPTY:
        printf("EMPTY\n");
        break;
      case OCCUPIED:
        printf("OCCUPIED\n");
        break;
    }
  }
}

// Main function
int main() {
  // Initialize the simulation
  initialize();

  // Update the simulation
  for (int i = 0; i < 100; i++) {
    update();
  }

  // Draw the simulation
  draw();

  return 0;
}