//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
   int n = 20; // number of cells in each row
   int m = 20; // number of cells in each column
   int open_cells = 0; // number of open cells at the end of the simulation
   
   srand(time(NULL)); // seed random number generator
   
   int grid[n][m]; // grid of cells, initialized to closed
   int i, j;
   
   for (i = 0; i < n; i++) {
      for (j = 0; j < m; j++) {
         grid[i][j] = 0; // initialize cell to closed
      }
   }
   
   for (int iteration = 0; iteration < 1000; iteration++) { // run simulation for 1000 iterations
      for (i = 0; i < n; i++) {
         for (j = 0; j < m; j++) {
            int adjacent_open = 0; // count of adjacent open cells
            int adjacent_cells[8]; // array of indices of adjacent cells
            
            // check adjacent cells for open cells
            adjacent_cells[0] = i - 1 >= 0? j : 0; // top-left
            adjacent_cells[1] = i + 1 < n? j : 0; // top-right
            adjacent_cells[2] = i - 1 >= 0? j + 1 : 0; // bottom-left
            adjacent_cells[3] = i + 1 < n? j + 1 : 0; // bottom-right
            adjacent_cells[4] = i - 1 >= 0? j - 1 : 0; // top-center
            adjacent_cells[5] = i + 1 < n? j - 1 : 0; // bottom-center
            adjacent_cells[6] = i - 1 >= 0? j + m - 1 : 0; // left-bottom
            adjacent_cells[7] = i + 1 < n? j + m - 1 : 0; // right-bottom
            
            // check adjacent cells for open cells
            for (int k = 0; k < 8; k++) {
               if (grid[adjacent_cells[k]][j] == 1) {
                  adjacent_open++;
               }
            }
            
            if (grid[i][j] == 0 && adjacent_open >= 2) { // cell is closed and adjacent to open cells
               grid[i][j] = 1; // set cell to open
               open_cells++;
            }
         }
      }
   }
   
   printf("Number of open cells at the end of the simulation: %d\n", open_cells);
   
   return 0;
}