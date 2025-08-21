//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 10
#define ROAD_LENGTH 100

typedef struct Car {
  int position;
  int direction;
  int speed;
} Car;

Car cars[MAX_CARS];

void initialize_cars() {
  for (int i = 0; i < MAX_CARS; i++) {
    cars[i].position = rand() % ROAD_LENGTH;
    cars[i].direction = rand() % 2;
    cars[i].speed = rand() % 5 + 1;
  }
}

void simulate_traffic() {
  time_t start_time = time(NULL);
  int time_elapsed = 0;

  while (time_elapsed < 60) {
    for (int i = 0; i < MAX_CARS; i++) {
      switch (cars[i].direction) {
        case 0:
          cars[i].position++;
          break;
        case 1:
          cars[i].position--;
          break;
      }

      if (cars[i].position >= ROAD_LENGTH) {
        cars[i].direction *= -1;
        cars[i].position = rand() % ROAD_LENGTH;
      } else if (cars[i].position <= 0) {
        cars[i].direction *= -1;
        cars[i].position = rand() % ROAD_LENGTH;
      }

      cars[i].speed++;
    }

    time_elapsed = time(NULL) - start_time;
  }
}

int main() {
  initialize_cars();
  simulate_traffic();

  return 0;
}