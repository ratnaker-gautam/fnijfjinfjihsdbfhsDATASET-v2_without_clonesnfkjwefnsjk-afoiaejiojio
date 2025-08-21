//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// The universe is a 2D array of cells, each of which can be either alive or dead.
char universe[100][100];

// The next universe is a 2D array of cells, which will hold the state of the universe in the next generation.
char next_universe[100][100];

// The size of the universe.
int size = 100;

// The number of generations to simulate.
int generations = 100;

// Initialize the universe with a random distribution of alive and dead cells.
void initialize_universe() {
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      universe[i][j] = (rand() % 2 == 0) ? '0' : '1';
    }
  }
}

// Print the universe to the console.
void print_universe() {
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      printf("%c", universe[i][j]);
    }
    printf("\n");
  }
}

// Count the number of alive neighbors of a cell.
int count_neighbors(int x, int y) {
  int count = 0;

  for (int i = -1; i <= 1; i++) {
    for (int j = -1; j <= 1; j++) {
      if (i == 0 && j == 0) {
        continue;
      }

      int neighbor_x = x + i;
      int neighbor_y = y + j;

      // Wrap around the edges of the universe.
      if (neighbor_x < 0) {
        neighbor_x = size - 1;
      } else if (neighbor_x >= size) {
        neighbor_x = 0;
      }

      if (neighbor_y < 0) {
        neighbor_y = size - 1;
      } else if (neighbor_y >= size) {
        neighbor_y = 0;
      }

      if (universe[neighbor_x][neighbor_y] == '1') {
        count++;
      }
    }
  }

  return count;
}

// Update the state of the universe for the next generation.
void update_universe() {
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      int neighbors = count_neighbors(i, j);

      // Apply the rules of the Game of Life.
      if (universe[i][j] == '1') {
        if (neighbors < 2 || neighbors > 3) {
          next_universe[i][j] = '0';
        } else {
          next_universe[i][j] = '1';
        }
      } else {
        if (neighbors == 3) {
          next_universe[i][j] = '1';
        } else {
          next_universe[i][j] = '0';
        }
      }
    }
  }

  // Copy the next universe into the universe.
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      universe[i][j] = next_universe[i][j];
    }
  }
}

int main() {
  srand(time(NULL));

  initialize_universe();
  print_universe();

  for (int i = 0; i < generations; i++) {
    update_universe();
    print_universe();
  }

  return 0;
}