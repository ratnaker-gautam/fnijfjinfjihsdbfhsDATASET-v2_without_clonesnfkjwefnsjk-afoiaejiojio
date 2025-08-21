//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 10
#define TURN_RADIUS 5

typedef struct Car {
  int x, y, facing, speed;
} Car;

Car car;

void move(int direction, int power) {
  switch (direction) {
    case 0:
      car.x++;
      break;
    case 1:
      car.x--;
      break;
    case 2:
      car.y++;
      break;
    case 3:
      car.y--;
      break;
  }

  car.speed = power;
}

void turn(int angle) {
  car.facing += angle;
  if (car.facing >= 360) {
    car.facing = 0;
  } else if (car.facing < 0) {
    car.facing = 359;
  }
}

int main() {
  car.x = 0;
  car.y = 0;
  car.facing = 0;
  car.speed = 0;

  srand(time(NULL));

  while (1) {
    int direction = rand() % 4;
    int power = rand() % MAX_SPEED;
    move(direction, power);

    int angle = rand() % TURN_RADIUS;
    turn(angle);

    printf("Car position: (%d, %d), facing: %d, speed: %d\n", car.x, car.y, car.facing, car.speed);

    sleep(1);
  }
}