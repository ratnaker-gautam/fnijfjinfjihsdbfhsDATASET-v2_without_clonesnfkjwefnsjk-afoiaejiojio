//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_VEHICLES 100
#define MAX_SPEED 10

typedef struct vehicle {
  int x;
  int y;
  int speed;
  int direction;
} vehicle;

void initialize_vehicles(vehicle *vehicles) {
  for (int i = 0; i < NUM_VEHICLES; i++) {
    vehicles[i].x = rand() % 1000;
    vehicles[i].y = rand() % 1000;
    vehicles[i].speed = rand() % MAX_SPEED;
    vehicles[i].direction = rand() % 4;
  }
}

void update_vehicles(vehicle *vehicles) {
  for (int i = 0; i < NUM_VEHICLES; i++) {
    switch (vehicles[i].direction) {
      case 0:
        vehicles[i].x += vehicles[i].speed;
        break;
      case 1:
        vehicles[i].y += vehicles[i].speed;
        break;
      case 2:
        vehicles[i].x -= vehicles[i].speed;
        break;
      case 3:
        vehicles[i].y -= vehicles[i].speed;
        break;
    }

    // Check for collisions
    for (int j = 0; j < NUM_VEHICLES; j++) {
      if (i == j) {
        continue;
      }

      if (vehicles[i].x == vehicles[j].x && vehicles[i].y == vehicles[j].y) {
        // Collision detected
        vehicles[i].speed = 0;
        vehicles[j].speed = 0;
      }
    }
  }
}

void draw_vehicles(vehicle *vehicles) {
  for (int i = 0; i < NUM_VEHICLES; i++) {
    printf("Vehicle %d: (%d, %d)\n", i, vehicles[i].x, vehicles[i].y);
  }
}

int main() {
  srand(time(NULL));

  vehicle vehicles[NUM_VEHICLES];

  initialize_vehicles(vehicles);

  for (int i = 0; i < 100; i++) {
    update_vehicles(vehicles);
    draw_vehicles(vehicles);
  }

  return 0;
}