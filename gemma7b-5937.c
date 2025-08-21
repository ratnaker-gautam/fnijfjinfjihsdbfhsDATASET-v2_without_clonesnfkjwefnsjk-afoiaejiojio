//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 10
#define MAX_LANE 3

typedef struct Car {
  int x, y, direction, speed, lane;
} Car;

Car cars[MAX_CARS];

void initialize_cars() {
  for (int i = 0; i < MAX_CARS; i++) {
    cars[i].x = 0;
    cars[i].y = 0;
    cars[i].direction = 1;
    cars[i].speed = 1;
    cars[i].lane = 0;
  }
}

void move_cars() {
  for (int i = 0; i < MAX_CARS; i++) {
    switch (cars[i].direction) {
      case 1:
        cars[i].x++;
        break;
      case 2:
        cars[i].x--;
        break;
      case 3:
        cars[i].y++;
        break;
      case 4:
        cars[i].y--;
        break;
    }

    if (cars[i].x >= MAX_LANE - 1) {
      cars[i].direction = 2;
    } else if (cars[i].x <= 0) {
      cars[i].direction = 1;
    }

    if (cars[i].y >= MAX_LANE - 1) {
      cars[i].direction = 4;
    } else if (cars[i].y <= 0) {
      cars[i].direction = 3;
    }
  }
}

void print_cars() {
  for (int i = 0; i < MAX_CARS; i++) {
    printf("Car %d: x = %d, y = %d, direction = %d, speed = %d, lane = %d\n", i, cars[i].x, cars[i].y, cars[i].direction, cars[i].speed, cars[i].lane);
  }
}

int main() {
  initialize_cars();
  move_cars();
  print_cars();

  return 0;
}