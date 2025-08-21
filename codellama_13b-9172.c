//Code Llama-13B DATASET v1.0 Category: Traffic Flow Simulation ; Style: romantic
/*
 * A romantic C traffic flow simulation program
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CAR_SPEED 10
#define TRAFFIC_LIGHT_DURATION 10

typedef struct {
  int car_id;
  int speed;
  int arrival_time;
  int departure_time;
} car_t;

void init_cars(car_t *cars, int num_cars) {
  for (int i = 0; i < num_cars; i++) {
    cars[i].car_id = i + 1;
    cars[i].speed = CAR_SPEED;
    cars[i].arrival_time = i * CAR_SPEED;
    cars[i].departure_time = i * CAR_SPEED;
  }
}

void simulate_traffic(car_t *cars, int num_cars) {
  int current_time = 0;
  int traffic_light = 0;

  while (current_time < TRAFFIC_LIGHT_DURATION) {
    for (int i = 0; i < num_cars; i++) {
      if (cars[i].arrival_time == current_time) {
        cars[i].departure_time = current_time + CAR_SPEED;
      }
    }
    current_time++;
    if (current_time == traffic_light) {
      traffic_light = current_time + TRAFFIC_LIGHT_DURATION;
    }
  }
}

int main() {
  int num_cars = 10;
  car_t cars[num_cars];
  init_cars(cars, num_cars);
  simulate_traffic(cars, num_cars);

  for (int i = 0; i < num_cars; i++) {
    printf("Car %d: arrival time = %d, departure time = %d\n", cars[i].car_id, cars[i].arrival_time, cars[i].departure_time);
  }

  return 0;
}