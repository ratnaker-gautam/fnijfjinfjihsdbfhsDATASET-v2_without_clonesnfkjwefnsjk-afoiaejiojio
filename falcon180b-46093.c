//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the grid size
#define GRID_SIZE 10

// Define the number of iterations
#define ITERATIONS 1000

// Define the number of initial drops
#define INITIAL_DROPS 10

// Define the colors for the cells
#define DRY '.'
#define WET 'X'

int main() {

   // Initialize the grid with dry cells
   char grid[GRID_SIZE][GRID_SIZE] = {{DRY}};

   // Initialize the number of drops
   int drops = INITIAL_DROPS;

   // Seed the random number generator
   srand(time(NULL));

   // Run the simulation for the specified number of iterations
   for (int i = 0; i < ITERATIONS; i++) {

      // Generate random coordinates for the drop
      int x = rand() % GRID_SIZE;
      int y = rand() % GRID_SIZE;

      // Check if the cell is already wet
      if (grid[x][y] == WET) {
         continue;
      }

      // Check if the drop should go through the cell
      if (rand() % 2 == 0) {
         grid[x][y] = WET;
         drops--;
      } else {
         grid[x][y] = DRY;
      }
   }

   // Print the final grid
   printf("The final grid:\n");
   for (int i = 0; i < GRID_SIZE; i++) {
      for (int j = 0; j < GRID_SIZE; j++) {
         printf("%c ", grid[i][j]);
      }
      printf("\n");
   }

   return 0;
}