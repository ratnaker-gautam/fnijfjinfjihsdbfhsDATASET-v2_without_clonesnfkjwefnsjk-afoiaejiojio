//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_LANE 3
#define NUM_CARS 5

typedef struct Car {
  int lane;
  int speed;
  int position;
} Car;

Car cars[NUM_CARS];

void initialize_cars() {
  for (int i = 0; i < NUM_CARS; i++) {
    cars[i].lane = rand() % NUM_LANE;
    cars[i].speed = rand() % 5 + 1;
    cars[i].position = rand() % 1000;
  }
}

void simulate_traffic_flow() {
  initialize_cars();

  for (int t = 0; t < 1000; t++) {
    for (int i = 0; i < NUM_CARS; i++) {
      cars[i].position += cars[i].speed;

      if (cars[i].position >= 1000) {
        cars[i].position = 0;
      }

      switch (cars[i].lane) {
        case 0:
          printf("Car %d is on lane 0, position %d\n", i, cars[i].position);
          break;
        case 1:
          printf("Car %d is on lane 1, position %d\n", i, cars[i].position);
          break;
        case 2:
          printf("Car %d is on lane 2, position %d\n", i, cars[i].position);
          break;
      }
    }

    printf("\n");
  }
}

int main() {
  simulate_traffic_flow();

  return 0;
}