//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: brave
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define NUM_CARS 10
#define MAX_SPEED 10

typedef struct Car {
  int x, y, speed, direction;
} Car;

Car cars[NUM_CARS];

void simulateTrafficFlow() {
  for (int i = 0; i < NUM_CARS; i++) {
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

    if (cars[i].speed > MAX_SPEED) {
      cars[i].speed = MAX_SPEED;
    }
  }
}

int main() {
  srand(time(NULL));

  for (int i = 0; i < NUM_CARS; i++) {
    cars[i].x = rand() % 10;
    cars[i].y = rand() % 10;
    cars[i].speed = rand() % MAX_SPEED;
    cars[i].direction = rand() % 4;
  }

  simulateTrafficFlow();

  for (int i = 0; i < NUM_CARS; i++) {
    printf("Car %d: x = %d, y = %d, speed = %d, direction = %d\n", i, cars[i].x, cars[i].y, cars[i].speed, cars[i].direction);
  }

  return 0;
}