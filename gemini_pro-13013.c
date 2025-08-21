//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the map
#define MAP_WIDTH 100
#define MAP_HEIGHT 100

// Define the car's position
int car_x = 0;
int car_y = 0;

// Define the destination
int dest_x = 99;
int dest_y = 99;

// Initialize the map
char map[MAP_WIDTH][MAP_HEIGHT];

// Initialize the car
struct car {
  int x;
  int y;
  int angle;
};

struct car car;

// Initialize the destination
struct destination {
  int x;
  int y;
};

struct destination dest;

// Initialize the GPS
struct gps {
  int x;
  int y;
  int angle;
};

struct gps gps;

// Initialize the simulation
int simulation_running = 1;

// Main function
int main() {
  // Initialize the random seed
  srand(time(NULL));

  // Initialize the map
  for (int i = 0; i < MAP_WIDTH; i++) {
    for (int j = 0; j < MAP_HEIGHT; j++) {
      map[i][j] = ' ';
    }
  }

  // Initialize the car
  car.x = 0;
  car.y = 0;
  car.angle = 0;

  // Initialize the destination
  dest.x = 99;
  dest.y = 99;

  // Initialize the GPS
  gps.x = 0;
  gps.y = 0;
  gps.angle = 0;

  // Main simulation loop
  while (simulation_running) {
    // Update the car's position
    car.x += cos(car.angle) * 1;
    car.y += sin(car.angle) * 1;

    // Update the GPS's position
    gps.x += cos(gps.angle) * 1;
    gps.y += sin(gps.angle) * 1;

    // Check if the car has reached the destination
    if (car.x == dest.x && car.y == dest.y) {
      simulation_running = 0;
    }

    // Draw the map
    for (int i = 0; i < MAP_WIDTH; i++) {
      for (int j = 0; j < MAP_HEIGHT; j++) {
        if (i == car.x && j == car.y) {
          map[i][j] = 'C';
        } else if (i == dest.x && j == dest.y) {
          map[i][j] = 'D';
        } else if (i == gps.x && j == gps.y) {
          map[i][j] = 'G';
        } else {
          map[i][j] = ' ';
        }
      }
    }

    // Print the map
    for (int i = 0; i < MAP_WIDTH; i++) {
      for (int j = 0; j < MAP_HEIGHT; j++) {
        printf("%c", map[i][j]);
      }
      printf("\n");
    }

    // Sleep for a bit
    usleep(100000);
  }

  // Print the final message
  printf("You have reached your destination!\n");

  return 0;
}