//GEMINI-pro DATASET v1.0 Category: Educational ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Declare constants
#define NUM_ROWS 10
#define NUM_COLS 10

// Declare global variables
int grid[NUM_ROWS][NUM_COLS];
int visited[NUM_ROWS][NUM_COLS];

// Function to print the grid
void print_grid() {
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

// Function to generate a random grid
void generate_random_grid() {
  srand(time(NULL));
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      grid[i][j] = rand() % 10;
    }
  }
}

// Function to find the shortest path from (0, 0) to (NUM_ROWS - 1, NUM_COLS - 1)
int find_shortest_path() {
  // Initialize the visited array
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      visited[i][j] = 0;
    }
  }

  // Create a queue to store the cells to be visited
  int queue[NUM_ROWS * NUM_COLS][2];
  int front = 0;
  int rear = 0;
  queue[rear][0] = 0;
  queue[rear][1] = 0;
  rear++;

  // While the queue is not empty, keep visiting cells
  while (front != rear) {
    int row = queue[front][0];
    int col = queue[front][1];
    front++;

    // If the cell has already been visited, skip it
    if (visited[row][col] == 1) {
      continue;
    }

    // If the cell is the destination cell, return the distance
    if (row == NUM_ROWS - 1 && col == NUM_COLS - 1) {
      return grid[row][col];
    }

    // Mark the cell as visited
    visited[row][col] = 1;

    // Add the adjacent cells to the queue
    if (row > 0) {
      queue[rear][0] = row - 1;
      queue[rear][1] = col;
      rear++;
    }
    if (row < NUM_ROWS - 1) {
      queue[rear][0] = row + 1;
      queue[rear][1] = col;
      rear++;
    }
    if (col > 0) {
      queue[rear][0] = row;
      queue[rear][1] = col - 1;
      rear++;
    }
    if (col < NUM_COLS - 1) {
      queue[rear][0] = row;
      queue[rear][1] = col + 1;
      rear++;
    }
  }

  // If the destination cell was not found, return -1
  return -1;
}

// Main function
int main() {
  // Generate a random grid
  generate_random_grid();

  // Print the grid
  printf("Grid:\n");
  print_grid();

  // Find the shortest path
  int shortest_path = find_shortest_path();

  // Print the shortest path
  printf("Shortest path: %d\n", shortest_path);

  return 0;
}