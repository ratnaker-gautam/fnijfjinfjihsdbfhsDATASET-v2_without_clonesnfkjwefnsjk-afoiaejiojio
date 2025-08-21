//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 10

typedef struct Car {
  int x, y, direction, speed;
  char status;
} Car;

Car car;

void initializeCar() {
  car.x = 0;
  car.y = 0;
  car.direction = 0;
  car.speed = 0;
  car.status = 'S';
}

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

  if (car.speed >= MAX_SPEED) {
    car.speed = MAX_SPEED;
  }
}

void changeDirection(int dir) {
  car.direction = dir;
}

int main() {
  initializeCar();

  // Simulate remote control car movement
  moveCar();
  moveCar();
  changeDirection(1);
  moveCar();
  moveCar();

  // Print car's final position
  printf("Car's position: (%d, %d)\n", car.x, car.y);

  return 0;
}