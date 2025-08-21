//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: romantic
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define NUM_CARS 5
#define MAX_SPEED 10

struct Car {
  int x, y, speed, direction;
  char name[20];
};

void simulateTrafficFlow(struct Car *cars) {
  for (int i = 0; i < NUM_CARS; i++) {
    cars[i].x++;
    switch (cars[i].direction) {
      case 1:
        cars[i].y++;
        break;
      case 2:
        cars[i].y--;
        break;
      case 3:
        cars[i].x--;
        break;
      case 4:
        cars[i].x++;
        break;
    }
  }

  for (int i = 0; i < NUM_CARS; i++) {
    printf("%s is at (%d, %d) traveling at %d km/h.\n", cars[i].name, cars[i].x, cars[i].y, cars[i].speed);
  }
}

int main() {
  struct Car cars[NUM_CARS];

  for (int i = 0; i < NUM_CARS; i++) {
    cars[i].x = rand() % MAX_SPEED;
    cars[i].y = rand() % MAX_SPEED;
    cars[i].speed = rand() % MAX_SPEED;
    cars[i].direction = rand() % 4 + 1;
    strcpy(cars[i].name, "Car #" + i);
  }

  simulateTrafficFlow(cars);

  return 0;
}