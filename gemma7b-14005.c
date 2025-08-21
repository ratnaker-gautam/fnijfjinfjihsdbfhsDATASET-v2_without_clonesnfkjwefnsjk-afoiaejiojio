//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: secure
#include <stdio.h>
#include <stdlib.h>

int main() {
  int **board = NULL;
  int rows = 0;
  int cols = 0;

  // Get the size of the board
  printf("Enter the number of rows: ");
  scanf("%d", &rows);

  printf("Enter the number of columns: ");
  scanf("%d", &cols);

  // Allocate memory for the board
  board = (int **)malloc(rows * sizeof(int *));
  for (int r = 0; r < rows; r++) {
    board[r] = (int *)malloc(cols * sizeof(int));
  }

  // Initialize the board
  for (int r = 0; r < rows; r++) {
    for (int c = 0; c < cols; c++) {
      board[r][c] = 0;
    }
  }

  // Play the game
  int game_over = 0;
  while (!game_over) {
    // Get the player's move
    int row = 0;
    int col = 0;
    printf("Enter the row: ");
    scanf("%d", &row);

    printf("Enter the column: ");
    scanf("%d", &col);

    // Check if the move is valid
    if (row < 0 || row >= rows) {
      printf("Invalid move.\n");
    } else if (col < 0 || col >= cols) {
      printf("Invalid move.\n");
    } else if (board[row][col] != 0) {
      printf("Invalid move.\n");
    } else {
      // Make the move
      board[row][col] = 1;

      // Check if the player has won
      game_over = check_win(board, rows, cols);

      // Print the board
      print_board(board, rows, cols);
    }
  }

  // Free the memory
  for (int r = 0; r < rows; r++) {
    free(board[r]);
  }
  free(board);

  return 0;
}

int check_win(int **board, int rows, int cols) {
  // Check for a win in the rows
  for (int r = 0; r < rows; r++) {
    for (int c = 0; c < cols - 1; c++) {
      if (board[r][c] == board[r][c + 1] && board[r][c] == board[r][c + 2] && board[r][c] == 1) {
        return 1;
      }
    }
  }

  // Check for a win in the columns
  for (int c = 0; c < cols; c++) {
    for (int r = 0; r < rows - 1; r++) {
      if (board[r][c] == board[r + 1][c] && board[r][c] == board[r + 2][c] && board[r][c] == 1) {
        return 1;
      }
    }
  }

  // Check for a win in the diagonal
  if (board[0][0] == board[1][1] && board[0][0] == board[2][2] && board[0][0] == 1) {
    return 1;
  } else if (board[0][cols - 1] == board[1][cols - 2] && board[0][cols - 1] == board[2][cols - 3] && board[0][cols - 1] == 1) {
    return 1;
  }

  // If there has not been a win, return 0
  return 0;
}

void print_board(int **board, int rows, int cols) {
  for (int r = 0; r < rows; r++) {
    for (int c = 0; c < cols; c++) {
      printf("%d ", board[r][c]);
    }
    printf("\n");
  }
}