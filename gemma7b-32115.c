//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

#define MAX_CARS 10

typedef struct Car {
  int x, y, direction, speed;
} Car;

Car cars[MAX_CARS];

void simulateTrafficFlow() {
  for (int i = 0; i < MAX_CARS; i++) {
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

    if (cars[i].x == 0 || cars[i].x == 10) {
      cars[i].direction = (cars[i].direction + 1) % 4;
    }

    if (cars[i].y == 0 || cars[i].y == 10) {
      cars[i].direction = (cars[i].direction + 1) % 4;
    }
  }
}

int main() {
  for (int i = 0; i < MAX_CARS; i++) {
    cars[i].x = rand() % 11;
    cars[i].y = rand() % 11;
    cars[i].direction = rand() % 4;
    cars[i].speed = rand() % 3;
  }

  simulateTrafficFlow();

  for (int i = 0; i < MAX_CARS; i++) {
    printf("Car %d: x = %d, y = %d, direction = %d, speed = %d\n", i, cars[i].x, cars[i].y, cars[i].direction, cars[i].speed);
  }

  return 0;
}