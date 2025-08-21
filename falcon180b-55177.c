//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 4
#define NUM_LANES 2
#define NUM_CARS 20
#define RED_LIGHT_DURATION 10
#define GREEN_LIGHT_DURATION 30
#define YELLOW_LIGHT_DURATION 5

typedef struct {
  int road;
  int lane;
  int dir;
  int speed;
} car_t;

void init_cars(car_t* cars) {
  int i;
  for (i = 0; i < NUM_CARS; i++) {
    cars[i].road = rand() % NUM_ROADS;
    cars[i].lane = rand() % NUM_LANES;
    cars[i].dir = rand() % 2;
    cars[i].speed = rand() % 10 + 1;
  }
}

void print_cars(car_t* cars, int num_cars) {
  int i;
  for (i = 0; i < num_cars; i++) {
    printf("Car %d: Road %d, Lane %d, Direction %d, Speed %d\n", i, cars[i].road, cars[i].lane, cars[i].dir, cars[i].speed);
  }
}

void update_cars(car_t* cars, int num_cars, int road, int lane, int dir, int speed) {
  int i;
  for (i = 0; i < num_cars; i++) {
    if (cars[i].road == road && cars[i].lane == lane && cars[i].dir == dir) {
      cars[i].speed = speed;
    }
  }
}

void simulate_traffic(car_t* cars, int num_cars, int road, int lane, int dir, int duration) {
  int i;
  for (i = 0; i < num_cars; i++) {
    if (cars[i].road == road && cars[i].lane == lane && cars[i].dir == dir) {
      if (duration == RED_LIGHT_DURATION) {
        printf("Car %d stopped at red light for %d seconds\n", i, duration);
      } else if (duration == GREEN_LIGHT_DURATION) {
        printf("Car %d moving at %d mph for %d seconds\n", i, cars[i].speed, duration);
      } else if (duration == YELLOW_LIGHT_DURATION) {
        printf("Car %d slowing down for yellow light for %d seconds\n", i, duration);
      }
    }
  }
}

int main() {
  car_t cars[NUM_CARS];
  init_cars(cars);
  print_cars(cars, NUM_CARS);

  int road = rand() % NUM_ROADS;
  int lane = rand() % NUM_LANES;
  int dir = rand() % 2;
  int speed = rand() % 10 + 1;

  simulate_traffic(cars, NUM_CARS, road, lane, dir, RED_LIGHT_DURATION);
  simulate_traffic(cars, NUM_CARS, road, lane, dir, GREEN_LIGHT_DURATION);
  simulate_traffic(cars, NUM_CARS, road, lane, dir, YELLOW_LIGHT_DURATION);

  return 0;
}