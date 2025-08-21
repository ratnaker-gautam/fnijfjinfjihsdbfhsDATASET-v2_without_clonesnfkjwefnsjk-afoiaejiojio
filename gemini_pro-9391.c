//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

// Define the road length and width
#define ROAD_LENGTH 100
#define ROAD_WIDTH 10

// Define the car types
#define CAR_TYPE_A 0
#define CAR_TYPE_B 1

// Define the car speeds
#define CAR_SPEED_A 1
#define CAR_SPEED_B 2

// Define the car lengths
#define CAR_LENGTH_A 2
#define CAR_LENGTH_B 3

// Define the number of cars
#define NUM_CARS 10

// Define the traffic light states
#define TRAFFIC_LIGHT_STATE_RED 0
#define TRAFFIC_LIGHT_STATE_YELLOW 1
#define TRAFFIC_LIGHT_STATE_GREEN 2

// Define the traffic light durations
#define TRAFFIC_LIGHT_DURATION_RED 10
#define TRAFFIC_LIGHT_DURATION_YELLOW 3
#define TRAFFIC_LIGHT_DURATION_GREEN 15

// Define the road
int road[ROAD_LENGTH][ROAD_WIDTH];

// Define the cars
struct car {
  int type;
  int speed;
  int length;
  int position;
};

struct car cars[NUM_CARS];

// Define the traffic light
int traffic_light_state = TRAFFIC_LIGHT_STATE_RED;
int traffic_light_duration = TRAFFIC_LIGHT_DURATION_RED;

// Initialize the road
void init_road() {
  for (int i = 0; i < ROAD_LENGTH; i++) {
    for (int j = 0; j < ROAD_WIDTH; j++) {
      road[i][j] = 0;
    }
  }
}

// Initialize the cars
void init_cars() {
  for (int i = 0; i < NUM_CARS; i++) {
    cars[i].type = rand() % 2;
    cars[i].speed = cars[i].type == CAR_TYPE_A ? CAR_SPEED_A : CAR_SPEED_B;
    cars[i].length = cars[i].type == CAR_TYPE_A ? CAR_LENGTH_A : CAR_LENGTH_B;
    cars[i].position = rand() % ROAD_LENGTH;
  }
}

// Initialize the traffic light
void init_traffic_light() {
  traffic_light_state = TRAFFIC_LIGHT_STATE_RED;
  traffic_light_duration = TRAFFIC_LIGHT_DURATION_RED;
}

// Update the road
void update_road() {
  // Move the cars
  for (int i = 0; i < NUM_CARS; i++) {
    if (traffic_light_state == TRAFFIC_LIGHT_STATE_GREEN || cars[i].position < traffic_light_duration) {
      cars[i].position += cars[i].speed;
    }
  }

  // Remove the cars that have reached the end of the road
  for (int i = 0; i < NUM_CARS; i++) {
    if (cars[i].position >= ROAD_LENGTH) {
      cars[i].position = 0;
    }
  }

  // Update the road
  for (int i = 0; i < ROAD_LENGTH; i++) {
    for (int j = 0; j < ROAD_WIDTH; j++) {
      road[i][j] = 0;
    }
  }

  // Place the cars on the road
  for (int i = 0; i < NUM_CARS; i++) {
    for (int j = 0; j < cars[i].length; j++) {
      road[cars[i].position + j][j] = cars[i].type + 1;
    }
  }

  // Update the traffic light
  if (traffic_light_duration <= 0) {
    traffic_light_state++;
    if (traffic_light_state == TRAFFIC_LIGHT_STATE_RED) {
      traffic_light_duration = TRAFFIC_LIGHT_DURATION_RED;
    } else if (traffic_light_state == TRAFFIC_LIGHT_STATE_YELLOW) {
      traffic_light_duration = TRAFFIC_LIGHT_DURATION_YELLOW;
    } else if (traffic_light_state == TRAFFIC_LIGHT_STATE_GREEN) {
      traffic_light_duration = TRAFFIC_LIGHT_DURATION_GREEN;
    }
  } else {
    traffic_light_duration--;
  }
}

// Draw the road
void draw_road() {
  printf("\n");
  for (int i = 0; i < ROAD_LENGTH; i++) {
    for (int j = 0; j < ROAD_WIDTH; j++) {
      if (road[i][j] == 0) {
        printf(" ");
      } else if (road[i][j] == CAR_TYPE_A + 1) {
        printf("A");
      } else if (road[i][j] == CAR_TYPE_B + 1) {
        printf("B");
      }
    }
    printf("\n");
  }
  printf("\n");
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the road, cars, and traffic light
  init_road();
  init_cars();
  init_traffic_light();

  // Update the road
  while (1) {
    update_road();

    // Draw the road
    draw_road();

    // Sleep for 100 milliseconds
    usleep(100000);
  }

  return 0;
}