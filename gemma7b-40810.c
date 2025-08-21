//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 10
#define MAX_LANE 3

typedef struct Car {
  int lane;
  int position;
  int direction;
} Car;

Car cars[MAX_CARS];

void update_cars() {
  for (int i = 0; i < MAX_CARS; i++) {
    switch (cars[i].direction) {
      case 0:
        cars[i].position++;
        break;
      case 1:
        cars[i].position--;
        break;
      case 2:
        cars[i].lane++;
        break;
      case 3:
        cars[i].lane--;
        break;
    }
  }
}

void collision_check() {
  for (int i = 0; i < MAX_CARS; i++) {
    for (int j = i + 1; j < MAX_CARS; j++) {
      if (cars[i].lane == cars[j].lane && cars[i].position == cars[j].position) {
        printf("COLLISION!!!\n");
        exit(1);
      }
    }
  }
}

int main() {
  srand(time(NULL));

  for (int i = 0; i < MAX_CARS; i++) {
    cars[i].lane = rand() % MAX_LANE;
    cars[i].position = rand() % 10;
    cars[i].direction = rand() % 4;
  }

  while (1) {
    update_cars();
    collision_check();
    printf("Current state:\n");
    for (int i = 0; i < MAX_CARS; i++) {
      printf("Car %d: lane %d, position %d, direction %d\n", i, cars[i].lane, cars[i].position, cars[i].direction);
    }
    sleep(1);
  }

  return 0;
}