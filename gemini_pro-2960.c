//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARS 100
#define ROAD_LENGTH 1000
#define MAX_SPEED 100

typedef struct car {
  int id;
  int position;
  int speed;
} car;

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Create an array of cars
  car cars[NUM_CARS];

  // Initialize the cars
  for (int i = 0; i < NUM_CARS; i++) {
    cars[i].id = i;
    cars[i].position = rand() % ROAD_LENGTH;
    cars[i].speed = rand() % MAX_SPEED;
  }

  // Run the simulation
  while (1) {
    // Update the positions of the cars
    for (int i = 0; i < NUM_CARS; i++) {
      cars[i].position += cars[i].speed;

      // Wrap around the cars if they reach the end of the road
      if (cars[i].position >= ROAD_LENGTH) {
        cars[i].position = 0;
      }
    }

    // Check for collisions
    for (int i = 0; i < NUM_CARS; i++) {
      for (int j = i + 1; j < NUM_CARS; j++) {
        if (cars[i].position == cars[j].position) {
          // There's a collision!

          // Print the details of the collision
          printf("Collision between car %d and car %d at position %d\n", cars[i].id, cars[j].id, cars[i].position);

          // Stop the simulation
          exit(0);
        }
      }
    }

    // Print the positions of the cars
    for (int i = 0; i < NUM_CARS; i++) {
      printf("Car %d is at position %d\n", cars[i].id, cars[i].position);
    }

    // Sleep for a while
    usleep(100000);
  }

  return 0;
}