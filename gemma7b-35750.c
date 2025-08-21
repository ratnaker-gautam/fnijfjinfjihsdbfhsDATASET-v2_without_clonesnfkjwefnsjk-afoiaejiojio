//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 10

typedef struct Car {
  int position;
  int direction;
  int speed;
} Car;

void move_cars(Car *cars) {
  for (int i = 0; i < MAX_CARS; i++) {
    switch (cars[i].direction) {
      case 1:
        cars[i].position++;
        break;
      case -1:
        cars[i].position--;
        break;
    }
  }
}

void collide_check(Car *cars) {
  for (int i = 0; i < MAX_CARS; i++) {
    for (int j = i + 1; j < MAX_CARS; j++) {
      if (cars[i].position == cars[j].position && cars[i].direction == cars[j].direction) {
        printf("Collision!\n");
        exit(1);
      }
    }
  }
}

int main() {
  srand(time(NULL));

  Car cars[MAX_CARS];
  for (int i = 0; i < MAX_CARS; i++) {
    cars[i].position = rand() % 10;
    cars[i].direction = rand() % 2 - 1;
    cars[i].speed = rand() % 5 + 1;
  }

  move_cars(cars);
  collide_check(cars);

  printf("All cars have moved.\n");

  return 0;
}