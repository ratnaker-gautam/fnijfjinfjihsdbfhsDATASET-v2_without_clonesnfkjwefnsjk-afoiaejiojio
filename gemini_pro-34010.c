//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: interoperable
#include <stdlib.h>
#include <stdio.h>

#define COLS 64
#define ROWS 32

typedef unsigned char cell_t;

#define ALIVE (cell_t)1
#define DEAD (cell_t)0
#define TOGGLE(cell) (cell = (cell == ALIVE) ? DEAD : ALIVE)

typedef struct {
  cell_t cells[ROWS][COLS];
  cell_t buf[ROWS][COLS];
} grid_t;

typedef enum {
  UP = 1,
  RIGHT = 2,
  DOWN = 4,
  LEFT = 8,
} direction_t;

// Returns a random integer in the range [0, max].
int random_int(int max) {
  return rand() % (max + 1);
}

// Initializes the grid to a random state.
void init_grid(grid_t *grid) {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      grid->cells[i][j] = random_int(1) ? ALIVE : DEAD;
    }
  }
}

// Counts the number of living neighbors of a cell.
int count_neighbors(grid_t *grid, int row, int col) {
  int count = 0;

  for (int i = -1; i <= 1; i++) {
    for (int j = -1; j <= 1; j++) {
      if (i == 0 && j == 0) continue;
      int neighbor_row = row + i;
      int neighbor_col = col + j;
      if (neighbor_row < 0 || neighbor_row >= ROWS ||
          neighbor_col < 0 || neighbor_col >= COLS) continue;
      count += grid->cells[neighbor_row][neighbor_col] == ALIVE;
    }
  }

  return count;
}

// Updates the grid to the next generation.
void update_grid(grid_t *grid) {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      int neighbors = count_neighbors(grid, i, j);
      if (grid->cells[i][j] == ALIVE) {
        if (neighbors < 2 || neighbors > 3) {
          grid->buf[i][j] = DEAD;
        } else {
          grid->buf[i][j] = ALIVE;
        }
      } else {
        if (neighbors == 3) {
          grid->buf[i][j] = ALIVE;
        } else {
          grid->buf[i][j] = DEAD;
        }
      }
    }
  }

  // Copy the buffer to the grid.
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      grid->cells[i][j] = grid->buf[i][j];
    }
  }
}

// Draws the grid to the console.
void draw_grid(grid_t *grid) {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      printf("%c", grid->cells[i][j] == ALIVE ? '*' : ' ');
    }
    printf("\n");
  }
}

// Moves a cell in a random direction.
void move_cell(grid_t *grid, int row, int col) {
  direction_t direction = (direction_t)random_int(3);
  int new_row = row, new_col = col;
  switch (direction) {
    case UP:
      new_row--;
      break;
    case RIGHT:
      new_col++;
      break;
    case DOWN:
      new_row++;
      break;
    case LEFT:
      new_col--;
      break;
  }
  if (new_row >= 0 && new_row < ROWS && new_col >= 0 && new_col < COLS) {
    grid->cells[row][col] = DEAD;
    grid->cells[new_row][new_col] = ALIVE;
  }
}

int main() {
  grid_t grid;

  init_grid(&grid);

  while (1) {
    // Update the grid.
    update_grid(&grid);

    // Draw the grid.
    draw_grid(&grid);

    // Move a random cell.
    move_cell(&grid, random_int(ROWS - 1), random_int(COLS - 1));

    // Sleep for 100 milliseconds.
    usleep(100000);
  }

  return 0;
}