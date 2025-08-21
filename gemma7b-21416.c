//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: puzzling
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 10
#define MAX_TURN 45

typedef struct Car {
  int x, y, direction, speed, turbo;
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

  if (car.turbo) {
    car.speed++;
  } else {
    car.speed--;
  }
}

void turnCar(int angle) {
  car.direction = (car.direction + angle) % MAX_TURN;
}

int main() {
  car.x = 0;
  car.y = 0;
  car.direction = 0;
  car.speed = MAX_SPEED;
  car.turbo = 0;

  while (1) {
    moveCar();
    turnCar(rand() % 10);
    sleep(1);
  }

  return 0;
}