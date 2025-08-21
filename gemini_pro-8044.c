//GEMINI-pro DATASET v1.0 Category: Pathfinding algorithms ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>

// Define the grid
int grid[10][10] = {
  {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
  {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
  {1, 0, 1, 1, 1, 1, 1, 1, 0, 1},
  {1, 0, 1, 0, 0, 0, 0, 1, 0, 1},
  {1, 0, 1, 1, 1, 1, 0, 1, 0, 1},
  {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
  {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
};

// Define the start and end points
int start[2] = {1, 1};
int end[2] = {8, 8};

// Function to print the grid
void printGrid() {
  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 10; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

// Function to find the path
int findPath(int start[2], int end[2]) {
  // Create a queue to store the cells to be visited
  int queue[100][2];
  int front = 0;
  int rear = 0;

  // Add the start cell to the queue
  queue[rear][0] = start[0];
  queue[rear][1] = start[1];
  rear++;

  // While the queue is not empty
  while (front != rear) {
    // Get the current cell from the queue
    int cell[2];
    cell[0] = queue[front][0];
    cell[1] = queue[front][1];
    front++;

    // Check if the current cell is the end cell
    if (cell[0] == end[0] && cell[1] == end[1]) {
      return 1;
    }

    // Check if the current cell is a valid cell
    if (grid[cell[0]][cell[1]] == 0) {
      // Add the adjacent cells to the queue
      if (cell[0] > 0) {
        queue[rear][0] = cell[0] - 1;
        queue[rear][1] = cell[1];
        rear++;
      }
      if (cell[0] < 9) {
        queue[rear][0] = cell[0] + 1;
        queue[rear][1] = cell[1];
        rear++;
      }
      if (cell[1] > 0) {
        queue[rear][0] = cell[0];
        queue[rear][1] = cell[1] - 1;
        rear++;
      }
      if (cell[1] < 9) {
        queue[rear][0] = cell[0];
        queue[rear][1] = cell[1] + 1;
        rear++;
      }
    }
  }

  // If the queue is empty, then there is no path
  return 0;
}

int main() {
  // Print the grid
  printGrid();

  // Find the path
  int result = findPath(start, end);

  // Print the result
  if (result) {
    printf("Path found!\n");
  } else {
    printf("No path found.\n");
  }

  return 0;
}