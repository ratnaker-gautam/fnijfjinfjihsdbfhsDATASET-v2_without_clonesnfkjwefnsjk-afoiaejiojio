//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROAD_WIDTH 10
#define ROAD_LENGTH 100
#define MAX_CARS 100
#define MAX_SPEED 10

typedef struct car {
  int position; // Position on the road
  int speed; // Speed of the car
} car;

car cars[MAX_CARS];

void init_cars() {
  // Initialize the cars with random positions and speeds
  for (int i = 0; i < MAX_CARS; i++) {
    cars[i].position = rand() % ROAD_LENGTH;
    cars[i].speed = rand() % MAX_SPEED;
  }
}

void move_cars() {
  // Move the cars forward by their speed
  for (int i = 0; i < MAX_CARS; i++) {
    cars[i].position += cars[i].speed;

    // Wrap around the end of the road
    if (cars[i].position >= ROAD_LENGTH) {
      cars[i].position = 0;
    }
  }
}

void check_collisions() {
  // Check for collisions between cars
  for (int i = 0; i < MAX_CARS; i++) {
    for (int j = i + 1; j < MAX_CARS; j++) {
      if (cars[i].position == cars[j].position) {
        // Collision!
        printf("Collision between cars %d and %d at position %d\n", i, j, cars[i].position);
      }
    }
  }
}

void print_road() {
  // Print the current state of the road
  for (int i = 0; i < ROAD_LENGTH; i++) {
    printf("-");
  }
  printf("\n");

  for (int i = 0; i < MAX_CARS; i++) {
    for (int j = 0; j < ROAD_WIDTH; j++) {
      if (cars[i].position == j) {
        printf("C");
      } else {
        printf(" ");
      }
    }
  }
  printf("\n");

  for (int i = 0; i < ROAD_LENGTH; i++) {
    printf("-");
  }
  printf("\n");
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the cars
  init_cars();

  // Main loop
  while (1) {
    // Move the cars
    move_cars();

    // Check for collisions
    check_collisions();

    // Print the road
    print_road();
  }

  return 0;
}