//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 10

typedef struct Car {
  int position;
  int direction;
  int speed;
} Car;

Car cars[MAX_CARS];

void initialize_cars() {
  for (int i = 0; i < MAX_CARS; i++) {
    cars[i].position = rand() % 100;
    cars[i].direction = rand() % 2;
    cars[i].speed = rand() % 5;
  }
}

void move_cars() {
  for (int i = 0; i < MAX_CARS; i++) {
    switch (cars[i].direction) {
      case 0:
        cars[i].position++;
        break;
      case 1:
        cars[i].position--;
        break;
    }

    if (cars[i].speed > 0) {
      cars[i].position += cars[i].speed;
    }
  }
}

void print_cars() {
  for (int i = 0; i < MAX_CARS; i++) {
    printf("Car %d: position %d, direction %d, speed %d\n", i, cars[i].position, cars[i].direction, cars[i].speed);
  }
}

int main() {
  initialize_cars();
  move_cars();
  print_cars();

  return 0;
}