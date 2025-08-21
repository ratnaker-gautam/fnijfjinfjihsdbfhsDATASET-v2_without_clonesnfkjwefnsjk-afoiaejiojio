//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Traffic light states
#define RED 0
#define YELLOW 1
#define GREEN 2

// Car states
#define STOPPED 0
#define MOVING 1

// Road segment lengths
#define SEGMENT_LENGTH 100

// Number of road segments
#define NUM_SEGMENTS 10

// Number of cars
#define NUM_CARS 100

// Speed limit (km/h)
#define SPEED_LIMIT 50

// Random number generator
#define RAND_MAX 32767

// Initialize the road segments
void init_road(int road[NUM_SEGMENTS]) {
  for (int i = 0; i < NUM_SEGMENTS; i++) {
    road[i] = GREEN;
  }
}

// Initialize the cars
void init_cars(int cars[NUM_CARS]) {
  for (int i = 0; i < NUM_CARS; i++) {
    cars[i] = STOPPED;
  }
}

// Update the traffic lights
void update_lights(int road[NUM_SEGMENTS]) {
  for (int i = 0; i < NUM_SEGMENTS; i++) {
    switch (road[i]) {
      case RED:
        road[i] = GREEN;
        break;
      case YELLOW:
        road[i] = RED;
        break;
      case GREEN:
        road[i] = YELLOW;
        break;
    }
  }
}

// Update the cars
void update_cars(int cars[NUM_CARS], int road[NUM_SEGMENTS]) {
  for (int i = 0; i < NUM_CARS; i++) {
    int current_segment = rand() % NUM_SEGMENTS;

    switch (cars[i]) {
      case STOPPED:
        if (road[current_segment] == GREEN) {
          cars[i] = MOVING;
        }
        break;
      case MOVING:
        if (road[current_segment] == RED) {
          cars[i] = STOPPED;
        } else {
          // Move the car forward one segment
          current_segment = (current_segment + 1) % NUM_SEGMENTS;
        }
        break;
    }
  }
}

// Draw the traffic simulation
void draw_traffic(int cars[NUM_CARS], int road[NUM_SEGMENTS]) {
  for (int i = 0; i < NUM_SEGMENTS; i++) {
    printf("+");
    for (int j = 0; j < SEGMENT_LENGTH; j++) {
      int num_cars = 0;
      for (int k = 0; k < NUM_CARS; k++) {
        if (cars[k] == MOVING && (k % NUM_SEGMENTS) == i) {
          num_cars++;
        }
      }
      if (num_cars > 0) {
        printf("=");
      } else {
        printf(" ");
      }
    }
    printf("+");
  }
  printf("\n");

  for (int i = 0; i < NUM_SEGMENTS; i++) {
    printf("|");
    switch (road[i]) {
      case RED:
        printf(" R ");
        break;
      case YELLOW:
        printf(" Y ");
        break;
      case GREEN:
        printf(" G ");
        break;
    }
    printf("|");
  }
  printf("\n");
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the road segments and cars
  int road[NUM_SEGMENTS];
  int cars[NUM_CARS];
  init_road(road);
  init_cars(cars);

  // Run the traffic simulation
  for (int i = 0; i < 1000; i++) {
    update_lights(road);
    update_cars(cars, road);
    draw_traffic(cars, road);
  }

  return 0;
}