//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: puzzling
#include <stdlib.h>
#include <time.h>

#define LEFT 0
#define RIGHT 1
#define FORWARD 2
#define BACK 3

typedef struct Car {
  int x, y;
  int direction;
  char color;
} Car;

Car car;

void moveCar() {
  switch (car.direction) {
    case LEFT:
      car.x--;
      break;
    case RIGHT:
      car.x++;
      break;
    case FORWARD:
      car.y++;
      break;
    case BACK:
      car.y--;
      break;
  }
}

void changeDirection(int dir) {
  car.direction = dir;
}

int main() {
  srand(time(NULL));

  car.x = rand() % 10;
  car.y = rand() % 10;
  car.direction = FORWARD;
  car.color = 'R';

  while (1) {
    moveCar();
    changeDirection(RIGHT);
    sleep(1);
  }

  return 0;
}