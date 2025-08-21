//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: lively
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 20

typedef struct Car {
  int x, y, direction, speed;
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

void handleInput() {
  char input = getchar();

  switch (input) {
    case 'w':
      car.direction = 0;
      break;
    case 'a':
      car.direction = 2;
      break;
    case 's':
      car.direction = 3;
      break;
    case 'd':
      car.direction = 1;
      break;
    case 'q':
      exit(0);
      break;
  }
}

int main() {
  car.x = 0;
  car.y = 0;
  car.direction = 0;
  car.speed = 0;

  while (1) {
    handleInput();
    moveCar();
    sleep(1);
  }

  return 0;
}