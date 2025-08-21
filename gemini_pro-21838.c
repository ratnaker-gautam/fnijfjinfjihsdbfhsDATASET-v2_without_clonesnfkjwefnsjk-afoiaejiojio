//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the map
#define MAP_WIDTH 100
#define MAP_HEIGHT 100
int map[MAP_WIDTH][MAP_HEIGHT];

// Define the car
#define CAR_X 50
#define CAR_Y 50
int car_x = CAR_X;
int car_y = CAR_Y;

// Define the destination
#define DEST_X 90
#define DEST_Y 90
int dest_x = DEST_X;
int dest_y = DEST_Y;

// Define the speed
#define SPEED 1

// Initialize the map
void init_map() {
  for (int i = 0; i < MAP_WIDTH; i++) {
    for (int j = 0; j < MAP_HEIGHT; j++) {
      map[i][j] = 0;
    }
  }
}

// Print the map
void print_map() {
  for (int i = 0; i < MAP_WIDTH; i++) {
    for (int j = 0; j < MAP_HEIGHT; j++) {
      printf("%d ", map[i][j]);
    }
    printf("\n");
  }
}

// Update the car's position
void update_car() {
  // Calculate the distance to the destination
  int dx = dest_x - car_x;
  int dy = dest_y - car_y;

  // Calculate the angle to the destination
  double angle = atan2(dy, dx);

  // Update the car's position
  car_x += SPEED * cos(angle);
  car_y += SPEED * sin(angle);
}

// Check if the car has reached the destination
int check_destination() {
  return (car_x == dest_x && car_y == dest_y);
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the map
  init_map();

  // Print the map
  print_map();

  // Update the car's position until it reaches the destination
  while (!check_destination()) {
    update_car();
    print_map();
  }

  // Print the final map
  print_map();

  return 0;
}