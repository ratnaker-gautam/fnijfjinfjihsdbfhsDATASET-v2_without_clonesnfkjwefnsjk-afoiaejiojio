//GEMINI-pro DATASET v1.0 Category: Chess AI ; Style: calm
#include <stdio.h>
#include <stdlib.h>

// The chessboard is represented as a 2D array of characters.
char board[8][8];

// The possible moves for a knight are stored in this array.
int knightMoves[8][2] = {
  { -2, -1 },
  { -2,  1 },
  { -1, -2 },
  { -1,  2 },
  {  1, -2 },
  {  1,  2 },
  {  2, -1 },
  {  2,  1 }
};

// This function checks if a given move is valid.
int isValidMove(int row, int col) {
  return row >= 0 && row < 8 && col >= 0 && col < 8 && board[row][col] == ' ';
}

// This function prints the chessboard.
void printBoard() {
  for (int i = 0; i < 8; i++) {
    for (int j = 0; j < 8; j++) {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }
}

// This function solves the knight's tour problem using a backtracking algorithm.
int solveKnightTour(int row, int col, int moveCount) {
  // If the knight has visited all 64 squares, the tour is complete.
  if (moveCount == 64) {
    return 1;
  }

  // Try all possible moves for the knight.
  for (int i = 0; i < 8; i++) {
    int newRow = row + knightMoves[i][0];
    int newCol = col + knightMoves[i][1];

    // If the move is valid, recursively call the function to check the next move.
    if (isValidMove(newRow, newCol)) {
      // Mark the square as visited.
      board[newRow][newCol] = 'K';

      // Recursively call the function to check the next move.
      if (solveKnightTour(newRow, newCol, moveCount + 1)) {
        return 1;
      }

      // If the recursive call fails, unmark the square as visited.
      board[newRow][newCol] = ' ';
    }
  }

  // If no valid moves were found, return 0 to indicate that the tour is not complete.
  return 0;
}

int main() {
  // Initialize the chessboard.
  for (int i = 0; i < 8; i++) {
    for (int j = 0; j < 8; j++) {
      board[i][j] = ' ';
    }
  }

  // Place the knight on the starting square.
  board[0][0] = 'K';

  // Solve the knight's tour problem.
  if (solveKnightTour(0, 0, 1)) {
    // Print the solution.
    printBoard();
  } else {
    printf("No solution found.\n");
  }

  return 0;
}