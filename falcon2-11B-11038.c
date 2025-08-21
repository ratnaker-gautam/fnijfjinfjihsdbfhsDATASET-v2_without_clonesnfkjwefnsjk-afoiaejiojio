//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
  // Initial state of the grid
  int grid[8][8] = {
     { 0, 0, 0, 0, 0, 0, 0, 0 },
     { 0, 0, 0, 0, 0, 0, 0, 0 },
     { 0, 0, 0, 0, 0, 0, 0, 0 },
     { 0, 0, 0, 0, 0, 0, 0, 0 },
     { 0, 0, 0, 0, 0, 0, 0, 0 },
     { 0, 0, 0, 0, 0, 0, 0, 0 },
     { 0, 0, 0, 0, 0, 0, 0, 0 },
     { 0, 0, 0, 0, 0, 0, 0, 0 }
  };
  
  // The rules for Conway's Game of Life
  int rules[] = {
     -1,  0,  0,  0,  0,  0,  0,  0,
      0, -1,  0,  0,  0,  0,  0,  0,
      0,  0, -1,  0,  0,  0,  0,  0,
      0,  0,  0, -1,  0,  0,  0,  0,
      0,  0,  0,  0, -1,  0,  0,  0,
      0,  0,  0,  0,  0, -1,  0,  0,
      0,  0,  0,  0,  0,  0, -1,  0,
      0,  0,  0,  0,  0,  0,  0, -1
  };
  
  // The number of generations to simulate
  int generations = 6;
  
  // Simulate the game of life
  for (int i = 0; i < generations; i++) {
     // Copy the current state of the grid to the next generation
     for (int j = 0; j < 8; j++) {
        for (int k = 0; k < 8; k++) {
            int count = 0;
            for (int l = 0; l < 8; l++) {
                for (int m = 0; m < 8; m++) {
                    if ((j == l && k == m) || (l == j && m == k)) {
                        count++;
                    }
                }
            }
            
            // Apply the rules of the game of life
            if (grid[j][k] == 0 && (count == 2 || count == 3)) {
                grid[j][k] = 1;
            } else if (grid[j][k] == 1 && (count < 2 || count > 3)) {
                grid[j][k] = 0;
            }
        }
     }
     
     // Print the grid at each generation
     printf("Generation %d\n", i+1);
     for (int j = 0; j < 8; j++) {
        for (int k = 0; k < 8; k++) {
            printf("%d ", grid[j][k]);
        }
        printf("\n");
     }
     printf("\n");
  }
  
  return 0;
}