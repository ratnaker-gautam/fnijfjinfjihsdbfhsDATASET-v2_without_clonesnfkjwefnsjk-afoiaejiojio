//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VEHICLES 100
#define MAX_SPEED 10
#define MIN_SPEED 1

typedef struct vehicle {
  int id;
  int speed;
  int lane;
  int position;
} vehicle;

void initialize_vehicles(vehicle *vehicles, int num_vehicles) {
  int i;
  for (i = 0; i < num_vehicles; i++) {
    vehicles[i].id = i;
    vehicles[i].speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
    vehicles[i].lane = rand() % 3;
    vehicles[i].position = rand() % 100;
  }
}

void update_vehicles(vehicle *vehicles, int num_vehicles) {
  int i;
  for (i = 0; i < num_vehicles; i++) {
    vehicles[i].position += vehicles[i].speed;
    if (vehicles[i].position >= 100) {
      vehicles[i].position = 0;
    }
  }
}

void draw_vehicles(vehicle *vehicles, int num_vehicles) {
  int i;
  for (i = 0; i < num_vehicles; i++) {
    printf("Vehicle %d: speed %d, lane %d, position %d\n", vehicles[i].id, vehicles[i].speed, vehicles[i].lane, vehicles[i].position);
  }
}

int main() {
  srand(time(NULL));

  int num_vehicles = 10;
  vehicle vehicles[MAX_VEHICLES];

  initialize_vehicles(vehicles, num_vehicles);

  int time = 0;
  while (time < 100) {
    update_vehicles(vehicles, num_vehicles);
    draw_vehicles(vehicles, num_vehicles);
    time++;
  }

  return 0;
}