//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 10
#define MAX_LANE 3

typedef struct Car {
  int lane;
  int position;
  int speed;
  int direction;
} Car;

Car cars[MAX_CARS];

void initialize_cars() {
  for (int i = 0; i < MAX_CARS; i++) {
    cars[i].lane = rand() % MAX_LANE;
    cars[i].position = rand() % 1000;
    cars[i].speed = rand() % 10;
    cars[i].direction = rand() % 2;
  }
}

void update_cars() {
  for (int i = 0; i < MAX_CARS; i++) {
    switch (cars[i].direction) {
      case 0:
        cars[i].position++;
        break;
      case 1:
        cars[i].position--;
        break;
    }

    if (cars[i].position >= 1000) {
      cars[i].direction = 1;
    }

    if (cars[i].position <= 0) {
      cars[i].direction = 0;
    }
  }
}

void print_cars() {
  for (int i = 0; i < MAX_CARS; i++) {
    printf("Car %d: lane %d, position %d, speed %d, direction %d\n", i + 1, cars[i].lane, cars[i].position, cars[i].speed, cars[i].direction);
  }
}

int main() {
  initialize_cars();
  update_cars();
  print_cars();

  return 0;
}