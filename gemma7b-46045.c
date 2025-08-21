//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: statistical
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAX_CARS 100
#define MAX_LANE 3

int main() {
  // Seed random number generator
  srand(time(NULL));

  // Create traffic light array
  int traffic_lights[MAX_LANE] = {0, 0, 0};

  // Create car array
  struct car {
    int lane;
    int position;
    int direction;
  } cars[MAX_CARS];

  // Initialize cars
  for (int i = 0; i < MAX_CARS; i++) {
    cars[i].lane = rand() % MAX_LANE;
    cars[i].position = rand() % 1000;
    cars[i].direction = rand() % 2;
  }

  // Simulate traffic flow
  while (1) {
    // Update traffic light status
    for (int i = 0; i < MAX_LANE; i++) {
      traffic_lights[i] = (traffic_lights[i] + 1) % 3;
    }

    // Move cars
    for (int i = 0; i < MAX_CARS; i++) {
      switch (cars[i].direction) {
        case 0:
          cars[i].position++;
          break;
        case 1:
          cars[i].position--;
          break;
      }

      // Check if car has reached its destination
      if (cars[i].position == 1000) {
        cars[i].direction = rand() % 2;
        cars[i].position = rand() % 1000;
      }
    }

    // Print traffic flow
    for (int i = 0; i < MAX_CARS; i++) {
      printf("Car %d: Lane %d, Position %d, Direction %d\n", i, cars[i].lane, cars[i].position, cars[i].direction);
    }

    // Sleep for a while
    sleep(1);
  }

  return 0;
}