//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_LANE 3
#define MAX_SPEED 5

typedef struct Car {
  int lane;
  int speed;
  int position;
} Car;

Car createCar() {
  Car car;
  car.lane = rand() % NUM_LANE;
  car.speed = rand() % MAX_SPEED + 1;
  car.position = rand() % 1000;
  return car;
}

void updateCar(Car *car) {
  car->position += car->speed;
  if (car->position >= 1000) {
    car->position = 0;
  }
  switch (car->lane) {
    case 0:
      car->speed = rand() % MAX_SPEED + 1;
      break;
    case 1:
      car->speed = rand() % MAX_SPEED + 1;
      break;
    case 2:
      car->speed = rand() % MAX_SPEED + 1;
      break;
  }
}

void drawCar(Car car) {
  printf("Car at lane %d, position %d, speed %d\n", car.lane, car.position, car.speed);
}

int main() {
  srand(time(NULL));
  Car car = createCar();
  updateCar(&car);
  drawCar(car);

  return 0;
}