//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_CARS 100
#define NUM_LANES 3
#define MAX_SPEED 100
#define MIN_SPEED 50
#define PROB_CHANGE_LANE 0.1
#define PROB_ACCELERATE 0.2
#define PROB_DECELERATE 0.3

typedef struct car {
  int lane;
  int speed;
} car;

void initialize_cars(car *cars) {
  for (int i = 0; i < NUM_CARS; i++) {
    cars[i].lane = rand() % NUM_LANES;
    cars[i].speed = rand() % (MAX_SPEED - MIN_SPEED) + MIN_SPEED;
  }
}

void print_cars(car *cars) {
  for (int i = 0; i < NUM_CARS; i++) {
    printf("Car %d is in lane %d and is traveling at %d mph.\n", i, cars[i].lane, cars[i].speed);
  }
}

void update_cars(car *cars) {
  for (int i = 0; i < NUM_CARS; i++) {
    // Check if the car should change lanes.
    if ((double)rand() / RAND_MAX < PROB_CHANGE_LANE) {
      int new_lane = rand() % NUM_LANES;
      if (new_lane != cars[i].lane) {
        cars[i].lane = new_lane;
      }
    }

    // Check if the car should accelerate.
    if ((double)rand() / RAND_MAX < PROB_ACCELERATE) {
      cars[i].speed++;
      if (cars[i].speed > MAX_SPEED) {
        cars[i].speed = MAX_SPEED;
      }
    }

    // Check if the car should decelerate.
    if ((double)rand() / RAND_MAX < PROB_DECELERATE) {
      cars[i].speed--;
      if (cars[i].speed < MIN_SPEED) {
        cars[i].speed = MIN_SPEED;
      }
    }
  }
}

int main() {
  srand(time(NULL));

  car cars[NUM_CARS];

  initialize_cars(cars);
  print_cars(cars);
  update_cars(cars);
  print_cars(cars);

  return 0;
}