//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of time steps (ticks) in the simulation
#define NTICKS 1000

// Define the width and height of the grid
#define WIDTH 20
#define HEIGHT 20

// Define the probability of a car entering the grid at any given time step
#define P_ENTER 0.1

// Define the maximum number of cars that can be on the grid at any given time
#define MAX_CARS 100

// Define the maximum speed of a car
#define MAX_SPEED 5

// Create a struct to represent a car
typedef struct car {
  int x;
  int y;
  int speed;
  int direction;
} car;

// Create an array of cars
car cars[MAX_CARS];

// Function to initialize the simulation
void init_simulation() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the cars array
  for (int i = 0; i < MAX_CARS; i++) {
    cars[i].x = -1;
    cars[i].y = -1;
    cars[i].speed = 0;
    cars[i].direction = -1;
  }
}

// Function to generate a new car
car generate_car() {
  // Create a new car
  car car;

  // Set the car's position to a random location on the grid
  car.x = rand() % WIDTH;
  car.y = rand() % HEIGHT;

  // Set the car's speed to a random value between 1 and MAX_SPEED
  car.speed = rand() % MAX_SPEED + 1;

  // Set the car's direction to a random value between 0 and 3
  car.direction = rand() % 4;

  // Return the new car
  return car;
}

// Function to update the simulation
void update_simulation() {
  // Loop through all the cars
  for (int i = 0; i < MAX_CARS; i++) {
    // If the car is on the grid
    if (cars[i].x != -1 && cars[i].y != -1) {
      // Update the car's position
      switch (cars[i].direction) {
        case 0:  // Up
          cars[i].y -= cars[i].speed;
          break;
        case 1:  // Right
          cars[i].x += cars[i].speed;
          break;
        case 2:  // Down
          cars[i].y += cars[i].speed;
          break;
        case 3:  // Left
          cars[i].x -= cars[i].speed;
          break;
      }

      // If the car has reached the edge of the grid, wrap it around
      if (cars[i].x < 0) {
        cars[i].x = WIDTH - 1;
      } else if (cars[i].x >= WIDTH) {
        cars[i].x = 0;
      }
      if (cars[i].y < 0) {
        cars[i].y = HEIGHT - 1;
      } else if (cars[i].y >= HEIGHT) {
        cars[i].y = 0;
      }
    }
  }

  // Generate a new car with a probability of P_ENTER
  if (rand() / (double)RAND_MAX < P_ENTER) {
    car new_car = generate_car();

    // Find an empty space on the grid to place the new car
    for (int i = 0; i < MAX_CARS; i++) {
      if (cars[i].x == -1 && cars[i].y == -1) {
        cars[i] = new_car;
        break;
      }
    }
  }
}

// Function to draw the simulation
void draw_simulation() {
  // Clear the screen
  system("clear");

  // Loop through all the cars
  for (int i = 0; i < MAX_CARS; i++) {
    // Print the car's position
    if (cars[i].x != -1 && cars[i].y != -1) {
      printf("(%d, %d)\n", cars[i].x, cars[i].y);
    }
  }
}

// Main function
int main() {
  // Initialize the simulation
  init_simulation();

  // Run the simulation for NTICKS time steps
  for (int i = 0; i < NTICKS; i++) {
    // Update the simulation
    update_simulation();

    // Draw the simulation
    draw_simulation();
  }

  return 0;
}