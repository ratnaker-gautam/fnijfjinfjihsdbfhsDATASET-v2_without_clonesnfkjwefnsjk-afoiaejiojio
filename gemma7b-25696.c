//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: rigorous
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define NUM_LANE 3
#define MAX_CARS 20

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
    cars[i].lane = rand() % NUM_LANE;
    cars[i].speed = rand() % 5 + 1;
    cars[i].direction = rand() % 2;
  }
}

void simulateTrafficFlow() {
  time_t tStart = time(NULL);
  while (time(NULL) - tStart < 10) {
    for (int i = 0; i < MAX_CARS; i++) {
      switch (cars[i].direction) {
        case 0:
          cars[i].position++;
          break;
        case 1:
          cars[i].position--;
          break;
      }

      if (cars[i].position > 100) {
        cars[i].position = 0;
      } else if (cars[i].position < 0) {
        cars[i].position = 100;
      }

      switch (cars[i].lane) {
        case 0:
          cars[i].lane = rand() % NUM_LANE;
          break;
        case 1:
          cars[i].lane = rand() % NUM_LANE;
          break;
        case 2:
          cars[i].lane = rand() % NUM_LANE;
          break;
      }
    }

    sleep(1);
  }
}

int main() {
  initializeCars();
  simulateTrafficFlow();

  return 0;
}