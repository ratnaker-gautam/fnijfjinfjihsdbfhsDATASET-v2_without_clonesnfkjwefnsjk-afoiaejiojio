//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>

#define NUM_LANE 3
#define NUM_CARS 10

typedef struct Car {
  int lane;
  int speed;
  int position;
} Car;

void simulate_traffic(Car *cars) {
  for (int i = 0; i < NUM_CARS; i++) {
    cars[i].position++;
    if (cars[i].position >= NUM_LANE * 10) {
      cars[i].position = 0;
    }

    switch (cars[i].lane) {
      case 0:
        if (cars[i].speed > 0) {
          cars[i].speed--;
        }
        break;
      case 1:
        if (cars[i].speed < 0) {
          cars[i].speed++;
        }
        break;
      case 2:
        if (cars[i].speed == 0) {
          cars[i].speed++;
        }
        break;
    }
  }
}

int main() {
  Car cars[NUM_CARS];

  for (int i = 0; i < NUM_CARS; i++) {
    cars[i].lane = rand() % NUM_LANE;
    cars[i].speed = rand() % 5;
    cars[i].position = rand() % 10;
  }

  for (int t = 0; t < 100; t++) {
    simulate_traffic(cars);
  }

  return 0;
}