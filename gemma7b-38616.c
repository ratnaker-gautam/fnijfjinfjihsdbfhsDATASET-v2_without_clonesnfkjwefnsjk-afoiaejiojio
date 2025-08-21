//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 10
#define MAX_TURN 45

typedef struct Car
{
  int x, y;
  int direction;
  int speed;
} Car;

Car car;

void moveCar()
{
  switch (car.direction)
  {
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

  car.speed--;

  if (car.speed <= 0)
  {
    car.direction = (car.direction + 1) % 4;
    car.speed = MAX_SPEED;
  }
}

int main()
{
  srand(time(NULL));

  car.x = rand() % 10;
  car.y = rand() % 10;
  car.direction = rand() % 4;
  car.speed = MAX_SPEED;

  while (1)
  {
    moveCar();
    printf("Car position: (%d, %d)\n", car.x, car.y);
    sleep(1);
  }

  return 0;
}