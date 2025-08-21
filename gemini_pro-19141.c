//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the vehicle's speed and turn rate
#define SPEED 10
#define TURN_RATE 5

// Define the maximum size of the map
#define MAX_SIZE 100

// Define the vehicle's position and orientation
int x = 0, y = 0, orientation = 0;

// Define the map
char map[MAX_SIZE][MAX_SIZE];

// Generate a random map
void generateMap() {
  for (int i = 0; i < MAX_SIZE; i++) {
    for (int j = 0; j < MAX_SIZE; j++) {
      map[i][j] = rand() % 2 == 0 ? '.' : '#';
    }
  }
}

// Print the map
void printMap() {
  for (int i = 0; i < MAX_SIZE; i++) {
    for (int j = 0; j < MAX_SIZE; j++) {
      printf("%c", map[i][j]);
    }
    printf("\n");
  }
}

// Update the vehicle's position and orientation
void updateVehicle(char command) {
  switch (command) {
    case 'w':
      x += SPEED * cos(orientation);
      y += SPEED * sin(orientation);
      break;
    case 's':
      x -= SPEED * cos(orientation);
      y -= SPEED * sin(orientation);
      break;
    case 'd':
      orientation += TURN_RATE;
      break;
    case 'a':
      orientation -= TURN_RATE;
      break;
  }
}

// Check if the vehicle has hit a wall
int hasHitWall() {
  return map[x][y] == '#';
}

// Main function
int main() {
  // Generate a random map
  generateMap();

  // Print the map
  printMap();

  // Get user input
  char command;
  while ((command = getchar()) != 'q') {
    // Update the vehicle's position and orientation
    updateVehicle(command);

    // Check if the vehicle has hit a wall
    if (hasHitWall()) {
      printf("Ouch! You hit a wall.\n");
    }

    // Print the updated map
    printMap();
  }

  return 0;
}