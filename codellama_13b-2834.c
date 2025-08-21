//Code Llama-13B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define NUM_CARS 100
#define TIME_STEP 1
#define MAX_SPEED 100
#define MAX_DISTANCE 1000
#define TRAFFIC_LIGHT_DURATION 5

struct car {
  int x;
  int y;
  int speed;
  bool is_stopped;
};

int main() {
  struct car cars[NUM_CARS];
  int car_index = 0;

  srand(time(NULL));

  while (true) {
    for (int i = 0; i < NUM_CARS; i++) {
      cars[i].x = rand() % MAX_DISTANCE;
      cars[i].y = rand() % MAX_DISTANCE;
      cars[i].speed = rand() % MAX_SPEED;
      cars[i].is_stopped = false;
    }

    for (int i = 0; i < TIME_STEP; i++) {
      for (int j = 0; j < NUM_CARS; j++) {
        if (cars[j].is_stopped) continue;
        cars[j].x += cars[j].speed;
        cars[j].y += cars[j].speed;
        if (cars[j].x > MAX_DISTANCE || cars[j].y > MAX_DISTANCE) {
          cars[j].is_stopped = true;
        }
      }
    }

    for (int i = 0; i < NUM_CARS; i++) {
      if (cars[i].is_stopped) continue;
      printf("Car %d: (%d, %d) at speed %d\n", i, cars[i].x, cars[i].y, cars[i].speed);
    }

    car_index++;
    if (car_index == TRAFFIC_LIGHT_DURATION) {
      printf("Traffic light change\n");
      car_index = 0;
    }

    sleep(1);
  }

  return 0;
}