//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the GPS navigation simulation parameters
#define MAP_SIZE 100
#define CAR_SPEED 50 // km/h
#define MAX_SPEED_LIMIT 120 // km/h
#define MIN_SPEED_LIMIT 30 // km/h
#define TURN_PROBABILITY 0.1

// Define the car's position and orientation
int car_x = 50;
int car_y = 50;
int car_orientation = 0; // 0 = north, 1 = east, 2 = south, 3 = west

// Define the map
int map[MAP_SIZE][MAP_SIZE];

// Initialize the map
void init_map() {
  for (int i = 0; i < MAP_SIZE; i++) {
    for (int j = 0; j < MAP_SIZE; j++) {
      map[i][j] = 0; // 0 = road, 1 = obstacle
    }
  }
}

// Print the map
void print_map() {
  for (int i = 0; i < MAP_SIZE; i++) {
    for (int j = 0; j < MAP_SIZE; j++) {
      if (map[i][j] == 0) {
        printf(".");
      } else {
        printf("#");
      }
    }
    printf("\n");
  }
}

// Update the car's position and orientation
void update_car() {
  // Get the user's input
  char input;
  printf("Enter a command (n/e/s/w/l/r/q): ");
  scanf(" %c", &input);

  // Update the car's position and orientation based on the user's input
  switch (input) {
    case 'n':
      if (car_orientation == 0) {
        car_y--;
      } else if (car_orientation == 2) {
        car_y++;
      }
      break;
    case 'e':
      if (car_orientation == 1) {
        car_x++;
      } else if (car_orientation == 3) {
        car_x--;
      }
      break;
    case 's':
      if (car_orientation == 0) {
        car_y++;
      } else if (car_orientation == 2) {
        car_y--;
      }
      break;
    case 'w':
      if (car_orientation == 1) {
        car_x--;
      } else if (car_orientation == 3) {
        car_x++;
      }
      break;
    case 'l':
      car_orientation = (car_orientation + 1) % 4;
      break;
    case 'r':
      car_orientation = (car_orientation - 1) % 4;
      break;
    case 'q':
      exit(0);
      break;
  }

  // Check if the car has reached the edge of the map
  if (car_x < 0 || car_x >= MAP_SIZE || car_y < 0 || car_y >= MAP_SIZE) {
    printf("You have reached the edge of the map.\n");
    exit(0);
  }

  // Check if the car has hit an obstacle
  if (map[car_x][car_y] == 1) {
    printf("You have hit an obstacle.\n");
    exit(0);
  }
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the map
  init_map();

  // Print the map
  print_map();

  // Update the car's position and orientation until the user quits
  while (1) {
    update_car();
  }

  return 0;
}