//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the size of the grid
#define GRID_SIZE 1000

// Define the number of edges that will be present initially
#define EDGE_COUNT 1000

// Define the number of iterations that will be performed
#define ITERATIONS 10000

// Function to initialize the grid with random edges
void initializeGrid() {
  int i, j;
  srand(time(NULL));
  for (i = 0; i < GRID_SIZE; i++) {
    for (j = 0; j < GRID_SIZE; j++) {
      int edge = rand() % EDGE_COUNT;
      if (edge == 0) {
        printf("*");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

// Function to simulate percolation
void simulatePercolation() {
  int i, j;
  int openEdges[GRID_SIZE][GRID_SIZE];
  int visited[GRID_SIZE][GRID_SIZE];
  int openCount = 0;
  int maxOpenCount = 0;
  int openCountArray[ITERATIONS];

  for (i = 0; i < GRID_SIZE; i++) {
    for (j = 0; j < GRID_SIZE; j++) {
      openEdges[i][j] = 0;
      visited[i][j] = 0;
    }
  }

  for (i = 0; i < GRID_SIZE; i++) {
    for (j = 0; j < GRID_SIZE; j++) {
      if (visited[i][j] == 0) {
        if (openEdges[i][j] == 1) {
          visited[i][j] = 1;
          openEdges[i][j] = 0;
        } else {
          visited[i][j] = 1;
          openEdges[i][j] = 1;
          openCount++;
          if (openCount > maxOpenCount) {
            maxOpenCount = openCount;
          }
        }
      }
    }
  }

  for (i = 0; i < ITERATIONS; i++) {
    printf("Iteration %d: %d\n", i + 1, openCount);
    openCountArray[i] = openCount;
  }

  printf("Maximum open count: %d\n", maxOpenCount);
  printf("Open count array: ");
  for (i = 0; i < ITERATIONS; i++) {
    printf("%d ", openCountArray[i]);
  }
  printf("\n");
}

int main() {
  initializeGrid();
  simulatePercolation();
  return 0;
}