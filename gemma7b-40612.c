//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: safe
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 20

typedef struct Car {
  int x, y;
  int direction;
  int speed;
} Car;

Car cars[MAX_CARS];

void initialize_cars() {
  for (int i = 0; i < MAX_CARS; i++) {
    cars[i].x = rand() % 1000;
    cars[i].y = rand() % 1000;
    cars[i].direction = rand() % 4;
    cars[i].speed = rand() % 5 + 1;
  }
}

void move_cars() {
  for (int i = 0; i < MAX_CARS; i++) {
    switch (cars[i].direction) {
      case 0:
        cars[i].x += cars[i].speed;
        break;
      case 1:
        cars[i].y += cars[i].speed;
        break;
      case 2:
        cars[i].x -= cars[i].speed;
        break;
      case 3:
        cars[i].y -= cars[i].speed;
        break;
    }
  }
}

void draw_cars() {
  for (int i = 0; i < MAX_CARS; i++) {
    printf("Car %d: (%d, %d), Direction: %d, Speed: %d\n", i, cars[i].x, cars[i].y, cars[i].direction, cars[i].speed);
  }
}

int main() {
  initialize_cars();
  move_cars();
  draw_cars();

  return 0;
}