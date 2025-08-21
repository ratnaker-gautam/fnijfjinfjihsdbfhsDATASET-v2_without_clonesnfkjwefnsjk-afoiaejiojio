//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Grid dimensions
#define WIDTH 100
#define HEIGHT 100

// Probability of a cell being open
#define P 0.5

// Colors
#define COLOR_OPEN "▓▓"
#define COLOR_CLOSED "  "

// Define the grid
int grid[WIDTH][HEIGHT];

// Function to generate a random grid
void generate_grid() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      grid[i][j] = (rand() % 100) < (P * 100) ? 1 : 0;
    }
  }
}

// Function to display the grid
void display_grid() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      printf("%s", grid[i][j] ? COLOR_OPEN : COLOR_CLOSED);
    }
    printf("\n");
  }
}

// Function to check if a cell is open
int is_open(int x, int y) {
  return grid[x][y] == 1;
}

// Function to check if a cell is closed
int is_closed(int x, int y) {
  return grid[x][y] == 0;
}

// Function to check if a cell is on the edge
int is_on_edge(int x, int y) {
  return x == 0 || x == WIDTH - 1 || y == 0 || y == HEIGHT - 1;
}

// Function to check if a cell is percolating
int is_percolating(int x, int y) {
  if (is_on_edge(x, y)) {
    return 1;
  }

  if (is_closed(x, y)) {
    return 0;
  }

  if (is_open(x, y)) {
    return is_percolating(x + 1, y) || is_percolating(x - 1, y) || is_percolating(x, y + 1) || is_percolating(x, y - 1);
  }

  return 0;
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Generate a random grid
  generate_grid();

  // Display the grid
  display_grid();

  // Check if the grid is percolating
  if (is_percolating(0, 0)) {
    printf("The grid is percolating.\n");
  } else {
    printf("The grid is not percolating.\n");
  }

  return 0;
}