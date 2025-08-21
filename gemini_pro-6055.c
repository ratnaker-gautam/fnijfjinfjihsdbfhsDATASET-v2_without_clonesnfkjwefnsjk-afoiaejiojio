//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARS 100
#define MAX_SPEED 100
#define MIN_SPEED 10
#define ROAD_LENGTH 1000

typedef struct car {
  int speed;
  int position;
} car;

void update_cars(car *cars, int num_cars, int road_length) {
  for (int i = 0; i < num_cars; i++) {
    // Update the car's speed.
    cars[i].speed += (rand() % 3) - 1;
    if (cars[i].speed < MIN_SPEED) {
      cars[i].speed = MIN_SPEED;
    } else if (cars[i].speed > MAX_SPEED) {
      cars[i].speed = MAX_SPEED;
    }

    // Update the car's position.
    cars[i].position += cars[i].speed;

    // Check if the car has reached the end of the road.
    if (cars[i].position >= road_length) {
      cars[i].position = 0;
    }
  }
}

void draw_cars(car *cars, int num_cars, int road_length) {
  // Create a string to represent the road.
  char road[road_length + 1];
  for (int i = 0; i < road_length; i++) {
    road[i] = ' ';
  }
  road[road_length] = '\0';

  // Draw the cars on the road.
  for (int i = 0; i < num_cars; i++) {
    road[cars[i].position] = 'C';
  }

  // Print the road to the console.
  printf("%s\n", road);
}

int main() {
  // Initialize the random number generator.
  srand(time(NULL));

  // Create an array of cars.
  car cars[NUM_CARS];

  // Initialize the cars.
  for (int i = 0; i < NUM_CARS; i++) {
    cars[i].speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
    cars[i].position = rand() % ROAD_LENGTH;
  }

  // Run the simulation.
  while (1) {
    // Update the cars.
    update_cars(cars, NUM_CARS, ROAD_LENGTH);

    // Draw the cars.
    draw_cars(cars, NUM_CARS, ROAD_LENGTH);
  }

  return 0;
}