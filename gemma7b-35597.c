//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Ada Lovelace
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAX_CARS 10
#define MAX_LANE 3

typedef struct Car {
  int x, y, direction, speed;
} Car;

Car cars[MAX_CARS];

void initialize_cars() {
  for (int i = 0; i < MAX_CARS; i++) {
    cars[i].x = rand() % MAX_LANE;
    cars[i].y = rand() % MAX_LANE;
    cars[i].direction = rand() % 2;
    cars[i].speed = rand() % 3;
  }
}

void move_cars() {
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

    cars[i].speed++;
    if (cars[i].speed > MAX_CARS) {
      cars[i].speed = MAX_CARS;
    }
  }
}

void draw_cars() {
  for (int i = 0; i < MAX_CARS; i++) {
    printf("%d %d ", cars[i].x, cars[i].y);
  }
  printf("\n");
}

int main() {
  initialize_cars();
  move_cars();
  draw_cars();

  return 0;
}