//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the road
#define ROAD_LENGTH 100
#define ROAD_WIDTH 20

// Define the cars
#define NUM_CARS 100
#define CAR_LENGTH 5
#define CAR_WIDTH 2

// Define the traffic light
#define LIGHT_DURATION 10

// Create the road
char road[ROAD_LENGTH][ROAD_WIDTH];

// Create the cars
struct car {
  int x;
  int y;
  int speed;
};

struct car cars[NUM_CARS];

// Create the traffic light
int light_state = 0;
int light_timer = 0;

// Initialize the simulation
void init() {
  // Initialize the road
  for (int i = 0; i < ROAD_LENGTH; i++) {
    for (int j = 0; j < ROAD_WIDTH; j++) {
      road[i][j] = ' ';
    }
  }

  // Initialize the cars
  for (int i = 0; i < NUM_CARS; i++) {
    cars[i].x = rand() % ROAD_LENGTH;
    cars[i].y = rand() % ROAD_WIDTH;
    cars[i].speed = rand() % 10 + 1;
  }

  // Initialize the traffic light
  light_state = 0;
  light_timer = 0;
}

// Update the simulation
void update() {
  // Update the cars
  for (int i = 0; i < NUM_CARS; i++) {
    // Check if the car is at the end of the road
    if (cars[i].x + CAR_LENGTH >= ROAD_LENGTH) {
      cars[i].x = 0;
    }

    // Check if the car is at the traffic light
    if (cars[i].x >= ROAD_LENGTH - 20 && light_state == 0) {
      cars[i].speed = 0;
    }

    // Update the car's position
    cars[i].x += cars[i].speed;
  }

  // Update the traffic light
  if (light_timer == LIGHT_DURATION) {
    light_state = 1 - light_state;
    light_timer = 0;
  } else {
    light_timer++;
  }
}

// Draw the simulation
void draw() {
  // Draw the road
  for (int i = 0; i < ROAD_LENGTH; i++) {
    for (int j = 0; j < ROAD_WIDTH; j++) {
      printf("%c", road[i][j]);
    }
    printf("\n");
  }

  // Draw the cars
  for (int i = 0; i < NUM_CARS; i++) {
    for (int j = 0; j < CAR_LENGTH; j++) {
      road[cars[i].x + j][cars[i].y + 1] = '=';
    }
  }

  // Draw the traffic light
  if (light_state == 0) {
    printf("    O    \n");
    printf("    O    \n");
    printf("    O    \n");
  } else {
    printf("    X    \n");
    printf("    X    \n");
    printf("    X    \n");
  }
}

// Main function
int main() {
  // Initialize the simulation
  init();

  // Run the simulation
  while (1) {
    // Update the simulation
    update();

    // Draw the simulation
    draw();
  }

  return 0;
}