//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 5
#define MAX_LANE 3

typedef struct Car {
  int x, y, direction, speed;
} Car;

Car cars[MAX_CARS];

void initializeCars() {
  for (int i = 0; i < MAX_CARS; i++) {
    cars[i].x = rand() % MAX_LANE;
    cars[i].y = rand() % MAX_LANE;
    cars[i].direction = rand() % 2;
    cars[i].speed = rand() % 5;
  }
}

void updateCars() {
  for (int i = 0; i < MAX_CARS; i++) {
    switch (cars[i].direction) {
      case 0:
        cars[i].x++;
        break;
      case 1:
        cars[i].x--;
        break;
    }

    if (cars[i].x < 0 || cars[i].x >= MAX_LANE) {
      cars[i].direction *= -1;
    }

    cars[i].speed++;
    if (cars[i].speed > MAX_CARS) {
      cars[i].speed = MAX_CARS;
    }
  }
}

void printCars() {
  for (int i = 0; i < MAX_CARS; i++) {
    printf("Car %d: (x, y) = (%d, %d), direction = %d, speed = %d\n", i + 1, cars[i].x, cars[i].y, cars[i].direction, cars[i].speed);
  }
}

int main() {
  initializeCars();
  updateCars();
  printCars();

  return 0;
}