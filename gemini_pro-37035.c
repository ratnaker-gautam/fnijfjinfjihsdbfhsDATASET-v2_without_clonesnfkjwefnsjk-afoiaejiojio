//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_VEHICLES 100
#define ROAD_LENGTH 1000
#define MAX_SPEED 100

typedef struct {
  int x;
  int v;
} Vehicle;

Vehicle vehicles[NUM_VEHICLES];

void init_vehicles() {
  for (int i = 0; i < NUM_VEHICLES; i++) {
    vehicles[i].x = rand() % ROAD_LENGTH;
    vehicles[i].v = rand() % MAX_SPEED;
  }
}

void update_vehicles() {
  for (int i = 0; i < NUM_VEHICLES; i++) {
    vehicles[i].x += vehicles[i].v;

    if (vehicles[i].x > ROAD_LENGTH) {
      vehicles[i].x = 0;
    } else if (vehicles[i].x < 0) {
      vehicles[i].x = ROAD_LENGTH;
    }

    for (int j = i + 1; j < NUM_VEHICLES; j++) {
      if (vehicles[i].x == vehicles[j].x) {
        vehicles[i].v -= 1;
        vehicles[j].v -= 1;
      }
    }
  }
}

void draw_vehicles() {
  for (int i = 0; i < NUM_VEHICLES; i++) {
    printf(".");
  }
  printf("\n");
}

int main() {
  srand(time(NULL));

  init_vehicles();

  while (1) {
    update_vehicles();
    draw_vehicles();
  }

  return 0;
}