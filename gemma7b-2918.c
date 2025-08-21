//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Claude Shannon
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAX_CARS 10
#define MAX_LANE 3

typedef struct Car {
  int x, y, speed, direction;
} Car;

Car cars[MAX_CARS];

void initializeCars() {
  for (int i = 0; i < MAX_CARS; i++) {
    cars[i].x = rand() % MAX_LANE;
    cars[i].y = rand() % MAX_LANE;
    cars[i].speed = rand() % 5;
    cars[i].direction = rand() % 4;
  }
}

void simulateTrafficFlow() {
  for (int t = 0; t < 1000; t++) {
    for (int i = 0; i < MAX_CARS; i++) {
      switch (cars[i].direction) {
        case 0:
          cars[i].x++;
          break;
        case 1:
          cars[i].x--;
          break;
        case 2:
          cars[i].y++;
          break;
        case 3:
          cars[i].y--;
          break;
      }

      if (cars[i].x >= MAX_LANE || cars[i].x < 0) {
        cars[i].direction ^= 1;
      }

      if (cars[i].y >= MAX_LANE || cars[i].y < 0) {
        cars[i].direction ^= 2;
      }
    }

    printf("%d ", t);
  }
}

int main() {
  initializeCars();
  simulateTrafficFlow();
  return 0;
}