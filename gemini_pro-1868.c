//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARS 100
#define ROAD_LENGTH 1000
#define MAX_SPEED 100

typedef struct car {
  int position;
  int speed;
} car;

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Create the array of cars
  car cars[NUM_CARS];

  // Initialize the positions and speeds of the cars
  for (int i = 0; i < NUM_CARS; i++) {
    cars[i].position = rand() % ROAD_LENGTH;
    cars[i].speed = rand() % MAX_SPEED;
  }

  // Simulate the traffic flow
  for (int t = 0; t < 1000; t++) {
    // Update the positions of the cars
    for (int i = 0; i < NUM_CARS; i++) {
      cars[i].position += cars[i].speed;

      // Wrap around the road if necessary
      if (cars[i].position >= ROAD_LENGTH) {
        cars[i].position -= ROAD_LENGTH;
      }
    }

    // Check for collisions
    for (int i = 0; i < NUM_CARS; i++) {
      for (int j = i + 1; j < NUM_CARS; j++) {
        if (cars[i].position == cars[j].position) {
          // Collision!
          cars[i].speed = 0;
          cars[j].speed = 0;
        }
      }
    }

    // Print the positions of the cars
    for (int i = 0; i < NUM_CARS; i++) {
      printf("%d ", cars[i].position);
    }
    printf("\n");
  }

  return 0;
}