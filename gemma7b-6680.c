//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CARS 10
#define MAX_SPEED 100

typedef struct Car {
  char name[20];
  int speed;
  int position;
  int direction;
} Car;

Car cars[MAX_CARS];

void initializeCars() {
  for (int i = 0; i < MAX_CARS; i++) {
    cars[i].name[0] = '\0';
    cars[i].speed = 0;
    cars[i].position = 0;
    cars[i].direction = 0;
  }
}

void moveCar(char *carName, int direction, int speed) {
  for (int i = 0; i < MAX_CARS; i++) {
    if (strcmp(cars[i].name, carName) == 0) {
      cars[i].direction = direction;
      cars[i].speed = speed;
    }
  }
}

void updateCars() {
  for (int i = 0; i < MAX_CARS; i++) {
    switch (cars[i].direction) {
      case 0:
        cars[i].position++;
        break;
      case 1:
        cars[i].position--;
        break;
      case 2:
        cars[i].position++;
        break;
      case 3:
        cars[i].position--;
        break;
    }
  }
}

int main() {
  initializeCars();

  moveCar("Car 1", 0, 20);
  moveCar("Car 2", 1, 10);
  moveCar("Car 3", 2, 30);

  updateCars();

  for (int i = 0; i < MAX_CARS; i++) {
    printf("%s is at position %d.\n", cars[i].name, cars[i].position);
  }

  return 0;
}