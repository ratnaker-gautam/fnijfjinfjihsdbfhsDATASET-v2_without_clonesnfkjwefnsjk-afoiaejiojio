//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: future-proof
#include <stdlib.h>
#include <time.h>

#define NUM_LANE 3
#define NUM_CARS 20

typedef struct Car {
  int lane;
  int position;
  int speed;
  int direction;
} Car;

Car cars[NUM_CARS];

void simulateTrafficFlow() {
  // Seed random number generator
  srand(time(NULL));

  // Move cars randomly
  for (int i = 0; i < NUM_CARS; i++) {
    cars[i].position++;

    // Change lane with probability
    if (rand() % 5 == 0) {
      cars[i].lane = (cars[i].lane + 1) % NUM_LANE;
    }

    // Adjust speed
    cars[i].speed = rand() % 5 + 1;

    // Change direction with probability
    if (rand() % 2 == 0) {
      cars[i].direction *= -1;
    }
  }
}

int main() {
  // Initialize cars
  for (int i = 0; i < NUM_CARS; i++) {
    cars[i].lane = rand() % NUM_LANE;
    cars[i].position = rand() % 100;
    cars[i].speed = rand() % 5 + 1;
    cars[i].direction = 1;
  }

  // Simulate traffic flow
  simulateTrafficFlow();

  // Print car positions
  for (int i = 0; i < NUM_CARS; i++) {
    printf("Car %d is in lane %d, position %d, speed %d, direction %d\n", i, cars[i].lane, cars[i].position, cars[i].speed, cars[i].direction);
  }

  return 0;
}