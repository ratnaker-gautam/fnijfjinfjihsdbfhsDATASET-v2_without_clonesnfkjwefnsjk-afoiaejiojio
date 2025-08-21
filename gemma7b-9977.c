//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>

#define MAX_CARS 10

typedef struct Car {
  char name[20];
  int speed;
  int position;
  int direction;
} Car;

Car cars[MAX_CARS];

void initializeCars() {
  for (int i = 0; i < MAX_CARS; i++) {
    cars[i].speed = 0;
    cars[i].position = 0;
    cars[i].direction = 0;
  }
}

void moveCars() {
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
        cars[i].direction = 3;
        break;
      case 3:
        cars[i].position--;
        cars[i].direction = 2;
        break;
    }
  }
}

void updateCars() {
  for (int i = 0; i < MAX_CARS; i++) {
    printf("%s is at position %d, speed %d.\n", cars[i].name, cars[i].position, cars[i].speed);
  }
}

int main() {
  initializeCars();

  // Simulate some car movement
  moveCars();
  moveCars();
  moveCars();

  updateCars();

  return 0;
}