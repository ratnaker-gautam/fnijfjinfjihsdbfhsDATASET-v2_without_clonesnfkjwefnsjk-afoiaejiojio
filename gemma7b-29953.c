//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 10

typedef struct Car {
  int x;
  int y;
  int direction;
  int speed;
} Car;

Car cars[MAX_CARS];

void initializeCars() {
  for (int i = 0; i < MAX_CARS; i++) {
    cars[i].x = rand() % 10;
    cars[i].y = rand() % 10;
    cars[i].direction = rand() % 4;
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
      case 2:
        cars[i].y++;
        break;
      case 3:
        cars[i].y--;
        break;
    }

    cars[i].x = (cars[i].x + cars[i].speed) % 10;
    cars[i].y = (cars[i].y + cars[i].speed) % 10;
  }
}

void drawCars() {
  for (int i = 0; i < MAX_CARS; i++) {
    printf("(");
    printf("%d", cars[i].x);
    printf(", ");
    printf("%d)", cars[i].y);
    printf("\n");
  }
}

int main() {
  initializeCars();
  updateCars();
  drawCars();

  return 0;
}