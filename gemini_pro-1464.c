//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Grid dimensions
#define WIDTH 20
#define HEIGHT 20

// Probability of a cell being open
#define P 0.5

// Types of cells
#define OPEN 1
#define CLOSED 0
#define VISITED 2

// Directions
#define UP 0
#define RIGHT 1
#define DOWN 2
#define LEFT 3

// Global variables
int grid[WIDTH][HEIGHT];
int visited[WIDTH][HEIGHT];

// Function prototypes
void generate_grid();
void print_grid();
int is_percolating();
void dfs(int x, int y);

int main() {
  // Set random seed
  srand(time(NULL));

  // Generate the grid
  generate_grid();

  // Print the grid
  print_grid();

  // Check if the grid is percolating
  if (is_percolating()) {
    printf("The grid is percolating.\n");
  } else {
    printf("The grid is not percolating.\n");
  }

  return 0;
}

void generate_grid() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      grid[i][j] = (rand() < (P * RAND_MAX)) ? OPEN : CLOSED;
      visited[i][j] = 0;
    }
  }
}

void print_grid() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      if (visited[i][j]==0) {
        printf("⬛"); // Closed cell
      } else if (visited[i][j]==1){
        printf("⬜"); // Open cell
      } else if (visited[i][j]==2) {
        printf("🟦"); // Visited cell
      }
    }
    printf("\n");
  }
}

int is_percolating() {
  // Start DFS from the top row
  for (int i = 0; i < WIDTH; i++) {
    if (grid[i][0] == OPEN) {
      dfs(i, 0);
    }
  }

  // Check if any cell in the bottom row has been visited
  for (int i = 0; i < WIDTH; i++) {
    if (visited[i][HEIGHT - 1] == 1) {
      return 1;
    }
  }

  // Otherwise, the grid is not percolating
  return 0;
}

void dfs(int x, int y) {
  // Mark the cell as visited
  visited[x][y] = 2;

  // Check if the cell is open
  if (grid[x][y] == OPEN) {
    // Recursively visit the neighboring cells
    if (x > 0 && visited[x-1][y] == 0) { dfs(x-1, y); } // Left
    if (x < WIDTH-1 && visited[x+1][y] == 0) { dfs(x+1, y); } // Right
    if (y > 0 && visited[x][y-1] == 0) { dfs(x, y-1); } // Up
    if (y < HEIGHT-1 && visited[x][y+1] == 0) { dfs(x, y+1); } // Down
  }
  visited[x][y] = 1;
}