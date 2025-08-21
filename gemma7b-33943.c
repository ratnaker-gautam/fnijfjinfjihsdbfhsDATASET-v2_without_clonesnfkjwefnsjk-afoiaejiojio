//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 10

typedef struct Car {
  int x, y;
  int direction;
  int speed;
} Car;

Car car;

void moveCar() {
  switch (car.direction) {
    case 0:
      car.x++;
      break;
    case 1:
      car.y++;
      break;
    case 2:
      car.x--;
      break;
    case 3:
      car.y--;
      break;
  }

  car.speed++;

  if (car.speed > MAX_SPEED) {
    car.speed = MAX_SPEED;
  }
}

void drawCar() {
  switch (car.direction) {
    case 0:
      printf("-> ");
      break;
    case 1:
      printf("v ");
      break;
    case 2:
      printf("<- ");
      break;
    case 3:
      printf("^ ");
      break;
  }

  printf("(%d, %d) ", car.x, car.y);
  printf("\n");
}

int main() {
  car.x = 0;
  car.y = 0;
  car.direction = 0;
  car.speed = 0;

  while (1) {
    moveCar();
    drawCar();
    sleep(1);
  }

  return 0;
}