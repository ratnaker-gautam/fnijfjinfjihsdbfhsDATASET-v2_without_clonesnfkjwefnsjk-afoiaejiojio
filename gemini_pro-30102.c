//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 9
#define NUM_BOXES 9
#define NUM_ROWS 9
#define NUM_COLS 9
#define NUM_VALUES 9

#define EMPTY 0

int grid[GRID_SIZE][GRID_SIZE];
int box[NUM_BOXES][NUM_VALUES];
int row[NUM_ROWS][NUM_VALUES];
int col[NUM_COLS][NUM_VALUES];

int backtrack(int);
int is_valid(int, int, int);
void print_grid();

int main() {
  srand(time(NULL));

  // Initialize the grid with random values
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = rand() % NUM_VALUES + 1;
    }
  }

  // Print the initial grid
  print_grid();

  // Solve the grid
  if (backtrack(0)) {
    printf("Solved!\n");
  } else {
    printf("No solution found.\n");
  }

  return 0;
}

int backtrack(int pos) {
  if (pos == GRID_SIZE * GRID_SIZE) {
    return 1;
  }

  int i = pos / GRID_SIZE;
  int j = pos % GRID_SIZE;

  if (grid[i][j] != EMPTY) {
    return backtrack(pos + 1);
  }

  for (int value = 1; value <= NUM_VALUES; value++) {
    if (is_valid(i, j, value)) {
      grid[i][j] = value;

      box[i / 3][value - 1]++;
      row[i][value - 1]++;
      col[j][value - 1]++;

      if (backtrack(pos + 1)) {
        return 1;
      }

      grid[i][j] = EMPTY;

      box[i / 3][value - 1]--;
      row[i][value - 1]--;
      col[j][value - 1]--;
    }
  }

  return 0;
}

int is_valid(int i, int j, int value) {
  int box_index = (i / 3) * 3 + j / 3;

  return box[box_index][value - 1] == 0 && row[i][value - 1] == 0 && col[j][value - 1] == 0;
}

void print_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
  printf("\n");
}