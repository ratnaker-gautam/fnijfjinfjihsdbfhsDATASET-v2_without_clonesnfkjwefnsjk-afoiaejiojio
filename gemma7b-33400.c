//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: sophisticated
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAX_CARS 10

typedef struct Car {
  int x;
  int y;
  int direction;
  int speed;
  int destination;
} Car;

Car cars[MAX_CARS];

void initializeCars() {
  for (int i = 0; i < MAX_CARS; i++) {
    cars[i].x = rand() % 10;
    cars[i].y = rand() % 10;
    cars[i].direction = rand() % 4;
    cars[i].speed = rand() % 3;
    cars[i].destination = rand() % MAX_CARS;
  }
}

void moveCars() {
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

    if (cars[i].x == cars[i].destination || cars[i].y == cars[i].destination) {
      cars[i].direction = rand() % 4;
      cars[i].speed = rand() % 3;
      cars[i].destination = rand() % MAX_CARS;
    }
  }
}

int main() {
  initializeCars();
  moveCars();

  for (int i = 0; i < MAX_CARS; i++) {
    printf("Car %d: x = %d, y = %d, direction = %d, speed = %d, destination = %d\n", i, cars[i].x, cars[i].y, cars[i].direction, cars[i].speed, cars[i].destination);
  }

  return 0;
}