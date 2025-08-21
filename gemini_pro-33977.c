//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 100
#define MAX_SPEED 10
#define MIN_SPEED 1
#define MAX_TIME 100

typedef struct {
  int speed;
  int position;
} Car;

int main() {
  // Initialize random number generator
  srand(time(NULL));

  // Create an array of cars
  Car cars[MAX_CARS];

  // Initialize the cars
  for (int i = 0; i < MAX_CARS; i++) {
    cars[i].speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
    cars[i].position = 0;
  }

  // Start the simulation
  for (int t = 0; t < MAX_TIME; t++) {
    // Update the positions of the cars
    for (int i = 0; i < MAX_CARS; i++) {
      cars[i].position += cars[i].speed;
    }

    // Check for collisions
    for (int i = 0; i < MAX_CARS; i++) {
      for (int j = i + 1; j < MAX_CARS; j++) {
        if (cars[i].position == cars[j].position) {
          // Collision detected!
          printf("Collision at time %d between cars %d and %d\n", t, i, j);
          return EXIT_FAILURE;
        }
      }
    }

    // Print the state of the simulation
    printf("Time: %d\n", t);
    for (int i = 0; i < MAX_CARS; i++) {
      printf("Car %d: speed = %d, position = %d\n", i, cars[i].speed, cars[i].position);
    }
    printf("\n");
  }

  // No collisions occurred
  printf("Simulation completed without any collisions\n");
  return EXIT_SUCCESS;
}