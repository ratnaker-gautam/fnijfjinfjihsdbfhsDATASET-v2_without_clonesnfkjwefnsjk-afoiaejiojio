//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: active
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAX_CARS 10

struct Car {
  int x, y, direction, speed;
  char color;
};

void simulateTrafficFlow(struct Car cars[], int numCars) {
  for (int i = 0; i < numCars; i++) {
    switch (cars[i].direction) {
      case 0:
        cars[i].x++;
        break;
      case 1:
        cars[i].y++;
        break;
      case 2:
        cars[i].x--;
        break;
      case 3:
        cars[i].y--;
        break;
    }

    // Randomize speed
    cars[i].speed = rand() % 5 + 1;

    // Move car
    switch (cars[i].speed) {
      case 1:
        cars[i].x++;
        break;
      case 2:
        cars[i].y++;
        break;
      case 3:
        cars[i].x--;
        break;
      case 4:
        cars[i].y--;
        break;
      case 5:
        cars[i].x++;
        cars[i].y++;
        break;
    }
  }
}

int main() {
  struct Car cars[MAX_CARS];
  int numCars = 5;

  // Initialize cars
  for (int i = 0; i < numCars; i++) {
    cars[i].x = rand() % 10;
    cars[i].y = rand() % 10;
    cars[i].direction = rand() % 4;
    cars[i].speed = rand() % 5 + 1;
    cars[i].color = 'A' + i;
  }

  // Simulate traffic flow
  simulateTrafficFlow(cars, numCars);

  // Print car positions
  for (int i = 0; i < numCars; i++) {
    printf("Car %c: (%d, %d)\n", cars[i].color, cars[i].x, cars[i].y);
  }

  return 0;
}