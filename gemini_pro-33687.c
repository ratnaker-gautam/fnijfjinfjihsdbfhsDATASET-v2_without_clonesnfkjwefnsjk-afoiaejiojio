//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: safe
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROAD_LENGTH 1000
#define MAX_VEHICLES 1000

typedef struct {
  int length;
  int num_lanes;
  int speed_limit;
  int num_vehicles;
  int vehicles[MAX_VEHICLES];
} Road;

typedef struct {
  int x;
  int y;
  int speed;
  int lane;
  int road;
} Vehicle;

Road roads[MAX_ROAD_LENGTH];
Vehicle vehicles[MAX_VEHICLES];

void init_roads() {
  for (int i = 0; i < MAX_ROAD_LENGTH; i++) {
    roads[i].length = rand() % 1000;
    roads[i].num_lanes = rand() % 3 + 1;
    roads[i].speed_limit = rand() % 100 + 1;
    roads[i].num_vehicles = 0;
    for (int j = 0; j < MAX_VEHICLES; j++) {
      roads[i].vehicles[j] = -1;
    }
  }
}

void init_vehicles() {
  for (int i = 0; i < MAX_VEHICLES; i++) {
    vehicles[i].x = rand() % MAX_ROAD_LENGTH;
    vehicles[i].y = rand() % roads[vehicles[i].x].num_lanes;
    vehicles[i].speed = rand() % roads[vehicles[i].x].speed_limit + 1;
    vehicles[i].lane = vehicles[i].y;
    vehicles[i].road = vehicles[i].x;
    roads[vehicles[i].x].vehicles[roads[vehicles[i].x].num_vehicles++] = i;
  }
}

void update_vehicles() {
  for (int i = 0; i < MAX_VEHICLES; i++) {
    int road = vehicles[i].road;
    int lane = vehicles[i].lane;
    int speed = vehicles[i].speed;

    // Check if the vehicle is at the end of the road.
    if (vehicles[i].x + speed >= roads[road].length) {
      // Move the vehicle to the next road.
      vehicles[i].road = (vehicles[i].road + 1) % MAX_ROAD_LENGTH;
      vehicles[i].x = 0;

      // Check if the vehicle is trying to enter a road that is full.
      if (roads[vehicles[i].road].num_vehicles == roads[vehicles[i].road].num_lanes) {
        // The vehicle must wait until the next time step.
        vehicles[i].speed = 0;
      } else {
        // The vehicle can enter the road.
        roads[vehicles[i].road].vehicles[roads[vehicles[i].road].num_vehicles++] = i;
      }
    } else {
      // Check if the vehicle is trying to change lanes.
      if (vehicles[i].y != lane) {
        // Check if the lane is clear.
        if (roads[road].vehicles[lane] == -1) {
          // The lane is clear.
          vehicles[i].y = lane;
        } else {
          // The lane is not clear.
          vehicles[i].speed = 0;
        }
      }

      // Check if the vehicle is trying to accelerate.
      if (vehicles[i].speed < roads[road].speed_limit) {
        // The vehicle can accelerate.
        vehicles[i].speed += 1;
      }

      // Check if the vehicle is trying to decelerate.
      if (vehicles[i].speed > 0) {
        // The vehicle can decelerate.
        vehicles[i].speed -= 1;
      }

      // Move the vehicle forward.
      vehicles[i].x += speed;
    }
  }
}

void draw_roads() {
  for (int i = 0; i < MAX_ROAD_LENGTH; i++) {
    for (int j = 0; j < roads[i].num_lanes; j++) {
      printf("|");
    }
    printf("\n");
  }
}

void draw_vehicles() {
  for (int i = 0; i < MAX_VEHICLES; i++) {
    int road = vehicles[i].road;
    int lane = vehicles[i].lane;
    int x = vehicles[i].x;

    printf("|");
    for (int j = 0; j < x; j++) {
      printf(" ");
    }
    printf("V");
    for (int j = x + 1; j < roads[road].length; j++) {
      printf(" ");
    }
    printf("|");
  }
  printf("\n");
}

int main() {
  init_roads();
  init_vehicles();

  while (1) {
    update_vehicles();
    draw_roads();
    draw_vehicles();
  }

  return 0;
}