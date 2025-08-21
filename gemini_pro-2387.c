//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of cars and the size of the road
#define NUM_CARS 100
#define ROAD_SIZE 1000

// Define the data structure for a car
typedef struct car {
  int position;
  int speed;
} car;

// Initialize the road with cars
void initialize_road(car* road) {
  for (int i = 0; i < NUM_CARS; i++) {
    road[i].position = rand() % ROAD_SIZE;
    road[i].speed = rand() % 10 + 1;
  }
}

// Update the position of the cars
void update_road(car* road) {
  for (int i = 0; i < NUM_CARS; i++) {
    road[i].position += road[i].speed;

    // If a car reaches the end of the road, wrap it around to the beginning
    if (road[i].position >= ROAD_SIZE) {
      road[i].position = 0;
    }
  }
}

// Check for collisions between cars
int check_collisions(car* road) {
  for (int i = 0; i < NUM_CARS; i++) {
    for (int j = i + 1; j < NUM_CARS; j++) {
      if (road[i].position == road[j].position) {
        return 1;
      }
    }
  }

  return 0;
}

// Print the road
void print_road(car* road) {
  for (int i = 0; i < ROAD_SIZE; i++) {
    int num_cars = 0;
    for (int j = 0; j < NUM_CARS; j++) {
      if (road[j].position == i) {
        num_cars++;
      }
    }

    printf("%d ", num_cars);
  }

  printf("\n");
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Initialize the road
  car road[NUM_CARS];
  initialize_road(road);

  // Run the simulation
  for (int i = 0; i < 1000; i++) {
    // Update the position of the cars
    update_road(road);

    // Check for collisions
    if (check_collisions(road)) {
      printf("Collision detected!\n");
      break;
    }

    // Print the road
    print_road(road);
  }

  return 0;
}