//Code Llama-13B DATASET v1.0 Category: Traffic Flow Simulation ; Style: thoughtful
// Traffic Flow Simulation in C
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define constants
#define MAX_CARS 100
#define MAX_TIME 600
#define MAX_LANES 3
#define MAX_CARS_PER_LANE 10
#define MAX_SPEED 50

// Define structs
typedef struct {
  int id;
  int lane;
  int speed;
  int time;
} Car;

typedef struct {
  int id;
  int lane;
  int speed;
  int time;
} Lane;

// Define functions
void update_cars(Car cars[], int n_cars, Lane lanes[], int n_lanes, int time);
void print_cars(Car cars[], int n_cars);
void print_lanes(Lane lanes[], int n_lanes);

int main() {
  // Initialize cars and lanes
  Car cars[MAX_CARS];
  Lane lanes[MAX_LANES];
  for (int i = 0; i < MAX_CARS; i++) {
    cars[i].id = i;
    cars[i].lane = rand() % MAX_LANES;
    cars[i].speed = rand() % MAX_SPEED;
    cars[i].time = 0;
  }
  for (int i = 0; i < MAX_LANES; i++) {
    lanes[i].id = i;
    lanes[i].lane = rand() % MAX_LANES;
    lanes[i].speed = rand() % MAX_SPEED;
    lanes[i].time = 0;
  }

  // Update cars and lanes
  for (int time = 0; time < MAX_TIME; time++) {
    update_cars(cars, MAX_CARS, lanes, MAX_LANES, time);
    print_cars(cars, MAX_CARS);
    print_lanes(lanes, MAX_LANES);
  }

  return 0;
}

// Update cars and lanes
void update_cars(Car cars[], int n_cars, Lane lanes[], int n_lanes, int time) {
  // Update cars
  for (int i = 0; i < n_cars; i++) {
    cars[i].time++;
    if (cars[i].time == 100) {
      cars[i].lane = (cars[i].lane + 1) % n_lanes;
      cars[i].time = 0;
    }
  }

  // Update lanes
  for (int i = 0; i < n_lanes; i++) {
    lanes[i].time++;
    if (lanes[i].time == 100) {
      lanes[i].speed = (lanes[i].speed + 1) % MAX_SPEED;
      lanes[i].time = 0;
    }
  }
}

// Print cars
void print_cars(Car cars[], int n_cars) {
  printf("Cars:\n");
  for (int i = 0; i < n_cars; i++) {
    printf("Car %d: lane %d, speed %d, time %d\n", cars[i].id, cars[i].lane, cars[i].speed, cars[i].time);
  }
}

// Print lanes
void print_lanes(Lane lanes[], int n_lanes) {
  printf("Lanes:\n");
  for (int i = 0; i < n_lanes; i++) {
    printf("Lane %d: lane %d, speed %d, time %d\n", lanes[i].id, lanes[i].lane, lanes[i].speed, lanes[i].time);
  }
}