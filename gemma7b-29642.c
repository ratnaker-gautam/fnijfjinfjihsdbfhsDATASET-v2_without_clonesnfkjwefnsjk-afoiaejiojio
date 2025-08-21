//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 10

typedef struct Car {
  int x, y, direction, speed;
} Car;

void update_traffic_flow(Car *cars, int num_cars) {
  for (int i = 0; i < num_cars; i++) {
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
  }
}

int main() {
  srand(time(NULL));

  Car cars[MAX_CARS];
  for (int i = 0; i < MAX_CARS; i++) {
    cars[i].x = rand() % 10;
    cars[i].y = rand() % 10;
    cars[i].direction = rand() % 4;
    cars[i].speed = rand() % 5;
  }

  int num_cars = rand() % MAX_CARS;

  update_traffic_flow(cars, num_cars);

  for (int i = 0; i < num_cars; i++) {
    printf("Car %d: x = %d, y = %d, direction = %d, speed = %d\n", i, cars[i].x, cars[i].y, cars[i].direction, cars[i].speed);
  }

  return 0;
}