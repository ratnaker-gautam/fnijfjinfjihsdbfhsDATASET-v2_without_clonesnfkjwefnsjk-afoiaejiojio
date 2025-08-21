//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define NUM_CARS 100
#define MAX_SPEED 10
#define ROAD_LENGTH 1000

// Car struct
typedef struct {
  int x; // Position on the road
  int v; // Speed
} Car;

// Initialize the road
void init_road(Car *cars) {
  for (int i = 0; i < NUM_CARS; i++) {
    cars[i].x = rand() % ROAD_LENGTH;
    cars[i].v = rand() % MAX_SPEED;
  }
}

// Update the road
void update_road(Car *cars) {
  for (int i = 0; i < NUM_CARS; i++) {
    // Update the car's position
    cars[i].x += cars[i].v;

    // Wrap around the road
    if (cars[i].x >= ROAD_LENGTH) {
      cars[i].x -= ROAD_LENGTH;
    } else if (cars[i].x < 0) {
      cars[i].x += ROAD_LENGTH;
    }

    // Check for collisions
    for (int j = i + 1; j < NUM_CARS; j++) {
      if (cars[i].x == cars[j].x) {
        // Collision!
        cars[i].v = 0;
        cars[j].v = 0;
      }
    }
  }
}

// Draw the road
void draw_road(Car *cars) {
  for (int i = 0; i < ROAD_LENGTH; i++) {
    int num_cars = 0;
    for (int j = 0; j < NUM_CARS; j++) {
      if (cars[j].x == i) {
        num_cars++;
      }
    }
    printf("%d", num_cars);
  }
  printf("\n");
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Initialize the road
  Car cars[NUM_CARS];
  init_road(cars);

  // Update the road
  for (int i = 0; i < 1000; i++) {
    update_road(cars);
    draw_road(cars);
  }

  return 0;
}