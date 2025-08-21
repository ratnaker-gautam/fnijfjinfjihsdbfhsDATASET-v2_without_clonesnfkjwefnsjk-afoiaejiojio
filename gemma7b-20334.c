//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 10
#define MAX_LANE 3

typedef struct Car {
  int position;
  int lane;
  int speed;
  int direction;
} Car;

Car cars[MAX_CARS];

void initializeCars() {
  for (int i = 0; i < MAX_CARS; i++) {
    cars[i].position = 0;
    cars[i].lane = 1;
    cars[i].speed = 5;
    cars[i].direction = 1;
  }
}

void simulateTrafficFlow() {
  time_t t = time(NULL);
  srand(t);

  for (int i = 0; i < MAX_CARS; i++) {
    cars[i].position += cars[i].speed * (double)rand() / RAND_MAX;

    if (cars[i].position >= MAX_LANE * 10) {
      cars[i].direction = -1;
    } else if (cars[i].position <= 0) {
      cars[i].direction = 1;
    }

    cars[i].lane = (cars[i].position / MAX_LANE) + 1;
  }
}

int main() {
  initializeCars();
  simulateTrafficFlow();

  for (int i = 0; i < MAX_CARS; i++) {
    printf("Car %d: Position %d, Lane %d, Speed %d, Direction %d\n", i, cars[i].position, cars[i].lane, cars[i].speed, cars[i].direction);
  }

  return 0;
}