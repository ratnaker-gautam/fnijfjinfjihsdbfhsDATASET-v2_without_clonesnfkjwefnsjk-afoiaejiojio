//GEMINI-pro DATASET v1.0 Category: Pathfinding algorithms ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>

// A mind-bending pathfinding algorithm that finds the shortest path between two points in a grid.

int main() {
  // The grid is represented as a two-dimensional array of integers, where each integer represents the cost of moving to that cell.
  int grid[10][10] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
  };

  // The start and end points are represented as two-dimensional arrays of integers.
  int start[2] = {0, 0};
  int end[2] = {9, 9};

  // The path is represented as a linked list of cells.
  struct cell {
    int x;
    int y;
    struct cell *next;
  };

  // The function findPath() finds the shortest path between two points in a grid.
  struct cell *findPath(int grid[10][10], int start[2], int end[2]) {
    // The open list is a list of cells that have been visited but not yet explored.
    struct cell *openList = NULL;

    // The closed list is a list of cells that have been explored.
    struct cell *closedList = NULL;

    // Add the start cell to the open list.
    struct cell *currentCell = malloc(sizeof(struct cell));
    currentCell->x = start[0];
    currentCell->y = start[1];
    currentCell->next = NULL;
    openList = currentCell;

    // While the open list is not empty, continue searching for the shortest path.
    while (openList != NULL) {
      // Get the cell with the lowest cost from the open list.
      currentCell = openList;
      struct cell *lowestCostCell = openList;
      while (currentCell != NULL) {
        if (currentCell->x == end[0] && currentCell->y == end[1]) {
          // The end cell has been found.
          return currentCell;
        }
        if (currentCell->x < lowestCostCell->x || currentCell->y < lowestCostCell->y) {
          lowestCostCell = currentCell;
        }
        currentCell = currentCell->next;
      }

      // Remove the cell with the lowest cost from the open list.
      openList = openList->next;

      // Add the cell with the lowest cost to the closed list.
      closedList = currentCell;

      // Get the neighbors of the cell with the lowest cost.
      struct cell *neighbors[4];
      neighbors[0] = malloc(sizeof(struct cell));
      neighbors[0]->x = currentCell->x + 1;
      neighbors[0]->y = currentCell->y;
      neighbors[0]->next = NULL;
      neighbors[1] = malloc(sizeof(struct cell));
      neighbors[1]->x = currentCell->x - 1;
      neighbors[1]->y = currentCell->y;
      neighbors[1]->next = NULL;
      neighbors[2] = malloc(sizeof(struct cell));
      neighbors[2]->x = currentCell->x;
      neighbors[2]->y = currentCell->y + 1;
      neighbors[2]->next = NULL;
      neighbors[3] = malloc(sizeof(struct cell));
      neighbors[3]->x = currentCell->x;
      neighbors[3]->y = currentCell->y - 1;
      neighbors[3]->next = NULL;

      // For each neighbor, check if it is a valid cell.
      for (int i = 0; i < 4; i++) {
        if (neighbors[i]->x >= 0 && neighbors[i]->x < 10 && neighbors[i]->y >= 0 && neighbors[i]->y < 10) {
          // The neighbor is a valid cell.

          // Check if the neighbor is in the closed list.
          struct cell *closedCell = closedList;
          while (closedCell != NULL) {
            if (closedCell->x == neighbors[i]->x && closedCell->y == neighbors[i]->y) {
              // The neighbor is in the closed list.
              continue;
            }
            closedCell = closedCell->next;
          }

          // The neighbor is not in the closed list.

          // Check if the neighbor is in the open list.
          struct cell *openCell = openList;
          while (openCell != NULL) {
            if (openCell->x == neighbors[i]->x && openCell->y == neighbors[i]->y) {
              // The neighbor is in the open list.

              // Check if the neighbor has a lower cost than the current cell.
              if (grid[neighbors[i]->x][neighbors[i]->y] < grid[currentCell->x][currentCell->y]) {
                // The neighbor has a lower cost than the current cell.

                // Update the neighbor's cost.
                openCell->x = neighbors[i]->x;
                openCell->y = neighbors[i]->y;
              }
            }
            openCell = openCell->next;
          }

          // The neighbor is not in the open list.

          // Add the neighbor to the open list.
          neighbors[i]->next = openList;
          openList = neighbors[i];
        }
      }
    }

    // The shortest path has not been found.
    return NULL;
  }

  // Find the shortest path between the start and end points.
  struct cell *path = findPath(grid, start, end);

  // Print the shortest path.
  while (path != NULL) {
    printf("(%d, %d)\n", path->x, path->y);
    path = path->next;
  }

  return 0;
}