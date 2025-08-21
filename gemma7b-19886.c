//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: paranoid
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define NUM_LANES 3
#define NUM_CARS 20

typedef struct Car {
  int lane;
  int position;
  int speed;
  int direction;
} Car;

Car cars[NUM_CARS];

void update_cars() {
  for (int i = 0; i < NUM_CARS; i++) {
    cars[i].position++;
    if (cars[i].speed > 0) {
      cars[i].position++;
    } else if (cars[i].speed < 0) {
      cars[i].position--;
    }
  }
}

void simulate_traffic() {
  update_cars();

  for (int i = 0; i < NUM_LANES; i++) {
    for (int j = 0; j < NUM_CARS; j++) {
      if (cars[j].lane == i) {
        printf("Car %d is on lane %d, position %d\n", j, i, cars[j].position);
      }
    }
  }
}

int main() {
  srand(time(NULL));

  for (int i = 0; i < NUM_CARS; i++) {
    cars[i].lane = rand() % NUM_LANES;
    cars[i].position = rand() % 100;
    cars[i].speed = rand() % 5 - 2;
    cars[i].direction = rand() % 2;
  }

  simulate_traffic();

  return 0;
}