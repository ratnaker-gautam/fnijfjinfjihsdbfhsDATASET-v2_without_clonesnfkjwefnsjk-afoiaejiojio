//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: mind-bending
// Immerse yourself in a labyrinth of vehicular choreography!

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h> // Sleep

// Constants to define the grid
#define WIDTH 100
#define HEIGHT 100

// Represent each cell with its occupants: 0 (empty), 1 (car), 2 (traffic light)
int grid[HEIGHT][WIDTH];

// Four cardinal directions
enum Direction { UP, DOWN, LEFT, RIGHT };

// Colors for traffic lights, in the spirit of ASCII art
char lightColors[][16] = {"\x1b[31m▓▓▓▓\x1b[0m", "\x1b[33m▒▒▒▒\x1b[0m", "\x1b[32m░░░░\x1b[0m"};

// Spawn vehicles within the grid
void spawn() {
  int i, j;
  srand(time(NULL));

  // Determine the number of initial vehicles based on the grid size
  int numVehicles = rand() % (WIDTH * HEIGHT / 100);

  for (i = 0; i < numVehicles; i++) {
    // Choose a random starting position
    j = rand() % (WIDTH * HEIGHT);
    grid[j / WIDTH][j % WIDTH] = 1;
  }
}

// Place traffic lights at crucial intersections
void placeTrafficLights() {
  int i, j;
  for (i = 0; i < HEIGHT; i += 20) {
    for (j = 0; j < WIDTH; j += 20) {
      grid[i][j] = 2;
    }
  }
}

// Define vehicle movement rules
void moveVehicle(int x, int y) {
  enum Direction direction = rand() % 4;
  int newX, newY;

  switch (direction) {
    case UP:
      newX = x - 1;
      newY = y;
      break;
    case DOWN:
      newX = x + 1;
      newY = y;
      break;
    case LEFT:
      newX = x;
      newY = y - 1;
      break;
    case RIGHT:
      newX = x;
      newY = y + 1;
      break;
  }

  // Wrap around the grid boundaries
  if (newX < 0)
    newX = HEIGHT - 1;
  else if (newX >= HEIGHT)
    newX = 0;
  if (newY < 0)
    newY = WIDTH - 1;
  else if (newY >= WIDTH)
    newY = 0;

  // Check for collisions
  if (grid[newX][newY] == 0) { // Empty cell, move into it
    grid[x][y] = 0;
    grid[newX][newY] = 1;
  }
}

// Update traffic light states
void updateTrafficLight(int x, int y) {
  int light = grid[x][y];
  light = (light + 1) % 3; // Cycle through colors
  grid[x][y] = light;
}

// Render the grid
void render() {
  int i, j;
  printf("\n\n");
  printf("▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓\n");
  for (i = 0; i < HEIGHT; i++) {
    for (j = 0; j < WIDTH; j++) {
      switch (grid[i][j]) {
        case 0:
          printf("░░");
          break;
        case 1:
          printf("██");
          break;
        case 2:
          printf("%s", lightColors[grid[i][j]]);
          break;
      }
    }
    printf("\n");
  }
  printf("▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓\n");
}

int main() {
  int i, j;

  // Initialize the grid
  for (i = 0; i < HEIGHT; i++) {
    for (j = 0; j < WIDTH; j++) {
      grid[i][j] = 0;
    }
  }

  // Place traffic lights
  placeTrafficLights();

  // Spawn vehicles
  spawn();

  // Simulation loop
  while (1) {
    usleep(50000); // Delay to slow down the rendering

    // Update traffic lights
    for (i = 0; i < HEIGHT; i++) {
      for (j = 0; j < WIDTH; j++) {
        if (grid[i][j] == 2) {
          updateTrafficLight(i, j);
        }
      }
    }

    // Move vehicles
    for (i = 0; i < HEIGHT; i++) {
      for (j = 0; j < WIDTH; j++) {
        if (grid[i][j] == 1) {
          moveVehicle(i, j);
        }
      }
    }

    // Render the updated grid
    render();
  }

  return 0;
}