//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: automated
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

void initializeCars() {
  for (int i = 0; i < MAX_CARS; i++) {
    cars[i].lane = rand() % MAX_LANE;
    cars[i].position = rand() % MAX_LANE;
    cars[i].speed = rand() % 5;
    cars[i].direction = rand() % 2;
  }
}

void simulateTrafficFlow() {
  for (int t = 0; t < 1000; t++) {
    for (int i = 0; i < MAX_CARS; i++) {
      switch (cars[i].direction) {
        case 0:
          cars[i].position++;
          if (cars[i].position >= MAX_LANE) {
            cars[i].direction = 1;
          }
          break;
        case 1:
          cars[i].position--;
          if (cars[i].position <= 0) {
            cars[i].direction = 0;
          }
          break;
      }
    }

    // Collision detection
    for (int i = 0; i < MAX_CARS; i++) {
      for (int j = i + 1; j < MAX_CARS; j++) {
        if (cars[i].lane == cars[j].lane && cars[i].position == cars[j].position) {
          // Collision!
          printf("Collision!\n");
          exit(1);
        }
      }
    }

    // Print car positions
    for (int i = 0; i < MAX_CARS; i++) {
      printf("Car %d: lane %d, position %d\n", i, cars[i].lane, cars[i].position);
    }

    // Sleep for a while
    sleep(1);
  }
}

int main() {
  initializeCars();
  simulateTrafficFlow();

  return 0;
}