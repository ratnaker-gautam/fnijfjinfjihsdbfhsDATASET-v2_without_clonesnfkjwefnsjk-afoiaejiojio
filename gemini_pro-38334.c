//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <assert.h>

#define BOARD_SIZE 9
#define EMPTY_CELL 0
#define NUM_DIGITS 9

struct SudokuBoard {
  int cells[BOARD_SIZE][BOARD_SIZE];
};

void print_board(struct SudokuBoard* board) {
  for (int row = 0; row < BOARD_SIZE; row++) {
    if (row % 3 == 0) {
      printf("---+---+---\n");
    }
    for (int col = 0; col < BOARD_SIZE; col++) {
      if (col % 3 == 0) {
        printf("| ");
      }
      printf("%d ", board->cells[row][col]);
    }
    printf("|\n");
  }
  printf("---+---+---\n");
}

int get_row(int cell) {
  return cell / BOARD_SIZE;
}

int get_col(int cell) {
  return cell % BOARD_SIZE;
}

int get_box(int cell) {
  int row = get_row(cell);
  int col = get_col(cell);
  return (row / 3) * 3 + (col / 3);
}

int is_valid_move(struct SudokuBoard* board, int cell, int value) {
  // Check if the value is already present in the row
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board->cells[get_row(cell)][i] == value) {
      return 0;
    }
  }

  // Check if the value is already present in the column
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board->cells[i][get_col(cell)] == value) {
      return 0;
    }
  }

  // Check if the value is already present in the box
  for (int i = 0; i < BOARD_SIZE; i++) {
    int row = get_row(i);
    int col = get_col(i);
    int box = get_box(i);
    if (box == get_box(cell) && board->cells[row][col] == value) {
      return 0;
    }
  }

  // The move is valid
  return 1;
}

int solve_sudoku(struct SudokuBoard* board) {
  // Iterate over all the empty cells
  for (int cell = 0; cell < BOARD_SIZE * BOARD_SIZE; cell++) {
    if (board->cells[get_row(cell)][get_col(cell)] == EMPTY_CELL) {
      // Try all possible values for the empty cell
      for (int value = 1; value <= NUM_DIGITS; value++) {
        if (is_valid_move(board, cell, value)) {
          // The move is valid, so set the cell to the value
          board->cells[get_row(cell)][get_col(cell)] = value;

          // Recursively solve the rest of the board
          if (solve_sudoku(board)) {
            return 1;
          } else {
            // The recursive call didn't find a solution, so reset the cell to empty
            board->cells[get_row(cell)][get_col(cell)] = EMPTY_CELL;
          }
        }
      }

      // No valid moves for the empty cell, so the board is unsolvable
      return 0;
    }
  }

  // All the cells are filled, so the board is solved
  return 1;
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Create a new Sudoku board
  struct SudokuBoard board;

  // Fill the board with random values
  for (int i = 0; i < BOARD_SIZE * BOARD_SIZE; i++) {
    board.cells[get_row(i)][get_col(i)] = rand() % NUM_DIGITS + 1;
  }

  // Print the original board
  printf("Original board:\n");
  print_board(&board);

  // Solve the board
  if (solve_sudoku(&board)) {
    // Print the solved board
    printf("Solved board:\n");
    print_board(&board);
  } else {
    printf("The board is unsolvable.\n");
  }

  return 0;
}