//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: rigorous
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define NUM_CARS 100
#define ROAD_LENGTH 1000
#define MAX_SPEED 100

typedef struct car {
  int position;
  int speed;
} car;

int main() {
  // Initialize the road
  car cars[NUM_CARS];
  for (int i = 0; i < NUM_CARS; i++) {
    cars[i].position = rand() % ROAD_LENGTH;
    cars[i].speed = rand() % MAX_SPEED;
  }

  // Simulate the traffic flow
  for (int t = 0; t < 1000; t++) {
    // Update the positions of the cars
    for (int i = 0; i < NUM_CARS; i++) {
      cars[i].position += cars[i].speed;
      if (cars[i].position > ROAD_LENGTH) {
        cars[i].position -= ROAD_LENGTH;
      }
      if (cars[i].position < 0) {
        cars[i].position += ROAD_LENGTH;
      }

      // Check for collisions
      for (int j = i + 1; j < NUM_CARS; j++) {
        if (cars[i].position == cars[j].position) {
          cars[i].speed = 0;
          cars[j].speed = 0;
        }
      }
    }

    // Print the state of the road
    for (int i = 0; i < NUM_CARS; i++) {
      printf("%d ", cars[i].position);
    }
    printf("\n");
  }

  return 0;
}