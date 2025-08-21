//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Universe size
#define SIZE 80

// Number of generations
#define GENERATIONS 100

// Define the universe
char universe[SIZE][SIZE];

// Function to initialize the universe
void init_universe() {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      // Randomly assign cells to be alive or dead
      universe[i][j] = (rand() % 2) ? 'X' : ' ';
    }
  }
}

// Function to count the number of alive neighbors of a cell
int count_neighbors(int x, int y) {
  int count = 0;
  for (int i = x - 1; i <= x + 1; i++) {
    for (int j = y - 1; j <= y + 1; j++) {
      // Check if the neighbor is within the universe and is alive
      if (i >= 0 && i < SIZE && j >= 0 && j < SIZE && universe[i][j] == 'X') {
        count++;
      }
    }
  }

  // Subtract 1 if the cell is alive (to avoid counting itself)
  if (universe[x][y] == 'X') {
    count--;
  }

  return count;
}

// Function to update the universe based on the rules of the Game of Life
void update_universe() {
  char new_universe[SIZE][SIZE];

  // Iterate over each cell in the universe
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      // Count the number of alive neighbors of the cell
      int neighbors = count_neighbors(i, j);

      // Apply the rules of the Game of Life
      if (universe[i][j] == 'X') {
        // If the cell is alive, it will die if it has less than 2 or more than 3 alive neighbors
        if (neighbors < 2 || neighbors > 3) {
          new_universe[i][j] = ' ';
        } else {
          new_universe[i][j] = 'X';
        }
      } else {
        // If the cell is dead, it will come to life if it has exactly 3 alive neighbors
        if (neighbors == 3) {
          new_universe[i][j] = 'X';
        } else {
          new_universe[i][j] = ' ';
        }
      }
    }
  }

  // Copy the new universe into the original universe
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      universe[i][j] = new_universe[i][j];
    }
  }
}

// Function to print the universe
void print_universe() {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      printf("%c", universe[i][j]);
    }
    printf("\n");
  }
}

int main() {
  // Initialize the universe
  init_universe();

  // Run the Game of Life for the specified number of generations
  for (int i = 0; i < GENERATIONS; i++) {
    // Update the universe
    update_universe();

    // Print the universe
    print_universe();

    // Sleep for 100 milliseconds to slow down the animation
    usleep(100000);
  }

  return 0;
}