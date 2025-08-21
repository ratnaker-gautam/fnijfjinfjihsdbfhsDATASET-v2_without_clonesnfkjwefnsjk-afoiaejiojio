//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

//Constants
#define GRID_SIZE 10
#define PROBABILITY_OF_BLOCKAGE 0.5

//Structs
typedef struct {
  int x;
  int y;
} Point;

//Function Declarations
int isBlocked(Point point);
void printGrid(int grid[GRID_SIZE][GRID_SIZE]);
int main();

//Function Implementations
int isBlocked(Point point) {
  return rand() < (RAND_MAX * PROBABILITY_OF_BLOCKAGE);
}

void printGrid(int grid[GRID_SIZE][GRID_SIZE]) {
  for(int i = 0; i < GRID_SIZE; i++) {
    for(int j = 0; j < GRID_SIZE; j++) {
      printf("%d", grid[i][j]);
    }
    printf("\n");
  }
}

int main() {
  //initialize random seed
  srand(time(NULL));

  //initialize grid
  int grid[GRID_SIZE][GRID_SIZE];

  //fill grid with random values
  for(int i = 0; i < GRID_SIZE; i++) {
    for(int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = isBlocked((Point){i,j});
    }
  }

  //print grid
  printGrid(grid);

  return 0;
}