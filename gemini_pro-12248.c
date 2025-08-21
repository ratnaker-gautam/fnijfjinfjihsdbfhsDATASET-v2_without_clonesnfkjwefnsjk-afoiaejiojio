//GEMINI-pro DATASET v1.0 Category: Pathfinding algorithms ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdbool.h>

// Define the grid size
#define GRID_SIZE 10

// Define the cell types
#define CELL_EMPTY 0
#define CELL_WALL 1
#define CELL_START 2
#define CELL_END 3

// Define the directions
#define DIR_UP 0
#define DIR_DOWN 1
#define DIR_LEFT 2
#define DIR_RIGHT 3

// Define the maximum number of steps
#define MAX_STEPS 100

// Define the grid
int grid[GRID_SIZE][GRID_SIZE];

// Define the start and end cells
int start_x, start_y;
int end_x, end_y;

// Define the queue
typedef struct queue_node {
  int x;
  int y;
  int steps;
} queue_node;

queue_node queue[MAX_STEPS];
int queue_front = 0;
int queue_back = 0;

// Function to add a node to the queue
void queue_push(int x, int y, int steps) {
  queue[queue_back].x = x;
  queue[queue_back].y = y;
  queue[queue_back].steps = steps;
  queue_back++;
}

// Function to remove a node from the queue
queue_node queue_pop() {
  queue_node node = queue[queue_front];
  queue_front++;
  return node;
}

// Function to check if the queue is empty
bool queue_is_empty() {
  return queue_front == queue_back;
}

// Function to check if a cell is valid
bool is_valid_cell(int x, int y) {
  return x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE && grid[x][y] != CELL_WALL;
}

// Function to find the path from the start to the end cell
int find_path() {
  // Initialize the queue
  queue_push(start_x, start_y, 0);

  // While the queue is not empty
  while (!queue_is_empty()) {
    // Get the next node from the queue
    queue_node node = queue_pop();

    // Check if the node is the end cell
    if (node.x == end_x && node.y == end_y) {
      return node.steps;
    }

    // Check if the node is a valid cell
    if (is_valid_cell(node.x, node.y)) {
      // Mark the cell as visited
      grid[node.x][node.y] = CELL_WALL;

      // Add the neighboring cells to the queue
      queue_push(node.x + 1, node.y, node.steps + 1);
      queue_push(node.x - 1, node.y, node.steps + 1);
      queue_push(node.x, node.y + 1, node.steps + 1);
      queue_push(node.x, node.y - 1, node.steps + 1);
    }
  }

  // No path found
  return -1;
}

// Main function
int main() {
  // Initialize the grid
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = CELL_EMPTY;
    }
  }

  // Set the start and end cells
  start_x = 0;
  start_y = 0;
  end_x = GRID_SIZE - 1;
  end_y = GRID_SIZE - 1;

  // Add some walls to the grid
  grid[3][3] = CELL_WALL;
  grid[3][4] = CELL_WALL;
  grid[3][5] = CELL_WALL;
  grid[4][3] = CELL_WALL;
  grid[4][5] = CELL_WALL;
  grid[5][3] = CELL_WALL;
  grid[5][4] = CELL_WALL;
  grid[5][5] = CELL_WALL;

  // Find the path from the start to the end cell
  int steps = find_path();

  // Print the path
  if (steps == -1) {
    printf("No path found.\n");
  } else {
    printf("Path found in %d steps.\n", steps);
  }

  return 0;
}