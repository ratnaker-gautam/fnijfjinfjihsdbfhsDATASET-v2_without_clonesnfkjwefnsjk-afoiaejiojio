//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: visionary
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

void moveCars(Car *cars) {
  for (int i = 0; i < MAX_CARS; i++) {
    cars[i].position++;
    switch (cars[i].direction) {
      case 0: // East
        if (cars[i].position >= MAX_LANE - 1) {
          cars[i].direction = 1;
          cars[i].position = 0;
        }
        break;
      case 1: // West
        if (cars[i].position <= 0) {
          cars[i].direction = 0;
          cars[i].position = MAX_LANE - 1;
        }
        break;
    }
  }
}

int main() {
  Car cars[MAX_CARS];
  for (int i = 0; i < MAX_CARS; i++) {
    cars[i].lane = rand() % MAX_LANE;
    cars[i].position = rand() % MAX_LANE;
    cars[i].speed = rand() % 10;
    cars[i].direction = rand() % 2;
  }

  time_t tStart = time(NULL);
  while (time(NULL) - tStart < 10) {
    moveCars(cars);
  }

  return 0;
}