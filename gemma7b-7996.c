//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 10
#define MAX_STEPS 1000

typedef struct Car {
  int x, y, direction, speed;
} Car;

void simulateTrafficFlow() {
  srand(time(NULL));

  Car cars[MAX_CARS];
  for (int i = 0; i < MAX_CARS; i++) {
    cars[i].x = rand() % MAX_STEPS;
    cars[i].y = rand() % MAX_STEPS;
    cars[i].direction = rand() % 4;
    cars[i].speed = rand() % 3;
  }

  for (int step = 0; step < MAX_STEPS; step++) {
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

      cars[i].x = (cars[i].x + MAX_STEPS) % MAX_STEPS;
      cars[i].y = (cars[i].y + MAX_STEPS) % MAX_STEPS;
    }

    printf("Step %d:\n", step);
    for (int i = 0; i < MAX_CARS; i++) {
      printf("Car %d: (x, y) = (%d, %d), direction = %d, speed = %d\n", i, cars[i].x, cars[i].y, cars[i].direction, cars[i].speed);
    }
  }
}

int main() {
  simulateTrafficFlow();

  return 0;
}