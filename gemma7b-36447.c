//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: unmistakable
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

void simulateTrafficFlow() {
  time_t t = time(NULL);
  srand(t);

  for (int i = 0; i < MAX_CARS; i++) {
    cars[i].position = rand() % 100;
    cars[i].direction = rand() % 2;
    cars[i].speed = rand() % 5 + 1;
  }

  for (int i = 0; i < MAX_CARS; i++) {
    switch (cars[i].direction) {
      case 0:
        cars[i].position++;
        break;
      case 1:
        cars[i].position--;
        break;
    }

    if (cars[i].position > 99) {
      cars[i].direction = 1;
    }

    if (cars[i].position < 0) {
      cars[i].direction = 0;
    }
  }
}

int main() {
  simulateTrafficFlow();

  for (int i = 0; i < MAX_CARS; i++) {
    printf("Car %d: position %d, direction %d, speed %d\n", i, cars[i].position, cars[i].direction, cars[i].speed);
  }

  return 0;
}