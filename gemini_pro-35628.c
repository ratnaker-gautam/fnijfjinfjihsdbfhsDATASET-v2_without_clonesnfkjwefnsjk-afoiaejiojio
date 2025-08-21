//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the size of the road
#define ROAD_SIZE 100

// Define the number of cars
#define NUM_CARS 10

// Define the speed of the cars
#define CAR_SPEED 10

// Define the probability of a car changing lanes
#define LANE_CHANGE_PROBABILITY 0.1

// Define the structure of a car
typedef struct {
  int position;
  int lane;
  int speed;
} car;

// Initialize the road
void init_road(car *road) {
  for (int i = 0; i < ROAD_SIZE; i++) {
    road[i].position = 0;
    road[i].lane = 0;
    road[i].speed = CAR_SPEED;
  }
}

// Update the position of the cars
void update_road(car *road) {
  for (int i = 0; i < ROAD_SIZE; i++) {

    // Move the car forward
    road[i].position += road[i].speed;

    // Check if the car is at the end of the road
    if (road[i].position >= ROAD_SIZE) {
      road[i].position = 0;
    }

    // Check if the car is too close to the car in front of it
    if (road[i].position < road[i - 1].position && road[i].lane == road[i - 1].lane) {
      road[i].speed--;
    }

    // Check if the car is too far from the car in front of it
    if (road[i].position > road[i + 1].position && road[i].lane == road[i + 1].lane) {
      road[i].speed++;
    }

    // Check if the car should change lanes
    if (rand() < LANE_CHANGE_PROBABILITY) {
      int new_lane = rand() % 3;
      while (new_lane == road[i].lane) {
        new_lane = rand() % 3;
      }
      road[i].lane = new_lane;
    }
  }
}

// Draw the road
void draw_road(car *road) {
  for (int i = 0; i < ROAD_SIZE; i++) {
    for (int j = 0; j < 3; j++) {
      if (road[i].lane == j) {
        printf("C");
      } else {
        printf(" ");
      }
    }
  }
  printf("\n");
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the road
  car road[ROAD_SIZE];
  init_road(road);

  // Update the road
  for (int i = 0; i < 100; i++) {
   //Sleep(200)
    update_road(road);
    draw_road(road);
  }
  return 0;
}