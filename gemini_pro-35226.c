//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the road size
#define ROAD_LENGTH 100
#define ROAD_WIDTH 10

// Define the car types
typedef enum {
  CAR_TYPE_PASSENGER,
  CAR_TYPE_TRUCK,
  CAR_TYPE_BUS
} CarType;

// Define the car states
typedef enum {
  CAR_STATE_STOPPED,
  CAR_STATE_MOVING,
  CAR_STATE_TURNING
} CarState;

// Define the car struct
typedef struct {
  CarType type;
  CarState state;
  int speed;
  int lane;
  int position;
} Car;

// Create the road
Car road[ROAD_LENGTH][ROAD_WIDTH];

// Initialize the road
void init_road() {
  for (int i = 0; i < ROAD_LENGTH; i++) {
    for (int j = 0; j < ROAD_WIDTH; j++) {
      road[i][j].type = CAR_TYPE_PASSENGER;
      road[i][j].state = CAR_STATE_STOPPED;
      road[i][j].speed = 0;
      road[i][j].lane = j;
      road[i][j].position = i;
    }
  }
}

// Print the road
void print_road() {
  for (int i = 0; i < ROAD_LENGTH; i++) {
    for (int j = 0; j < ROAD_WIDTH; j++) {
      switch (road[i][j].state) {
        case CAR_STATE_STOPPED:
          printf(" ");
          break;
        case CAR_STATE_MOVING:
          printf("*");
          break;
        case CAR_STATE_TURNING:
          printf("#");
          break;
      }
    }
    printf("\n");
  }
}

// Update the road
void update_road() {
  // Update the positions of the cars
  for (int i = 0; i < ROAD_LENGTH; i++) {
    for (int j = 0; j < ROAD_WIDTH; j++) {
      if (road[i][j].state == CAR_STATE_MOVING) {
        road[i][j].position += road[i][j].speed;
      }
    }
  }

  // Check for collisions
  for (int i = 0; i < ROAD_LENGTH; i++) {
    for (int j = 0; j < ROAD_WIDTH; j++) {
      if (road[i][j].state == CAR_STATE_MOVING) {
        for (int k = 0; k < ROAD_WIDTH; k++) {
          if (road[i][k].state == CAR_STATE_MOVING && j != k) {
            if (road[i][j].position == road[i][k].position && road[i][j].lane == road[i][k].lane) {
              road[i][j].state = CAR_STATE_STOPPED;
              road[i][k].state = CAR_STATE_STOPPED;
            }
          }
        }
      }
    }
  }
}

// Main function
int main() {
  // Initialize the road
  init_road();

  // Print the road
  print_road();

  // Update the road
  update_road();

  // Print the road
  print_road();

  return 0;
}