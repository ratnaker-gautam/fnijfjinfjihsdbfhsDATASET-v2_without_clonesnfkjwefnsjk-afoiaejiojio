//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 25

// The game board.
char board[HEIGHT][WIDTH];

// The next generation of the game board.
char nextBoard[HEIGHT][WIDTH];

// The number of living neighbors for each cell.
int neighborCount[HEIGHT][WIDTH];

// Initialize the game board.
void initBoard() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = ' ';
    }
  }
}

// Print the game board.
void printBoard() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", board[i][j]);
    }
    printf("\n");
  }
}

// Count the number of living neighbors for each cell.
void countNeighbors() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      neighborCount[i][j] = 0;
      if (i > 0 && j > 0 && board[i-1][j-1] == '*') neighborCount[i][j]++;
      if (i > 0 && board[i-1][j] == '*') neighborCount[i][j]++;
      if (i > 0 && j < WIDTH-1 && board[i-1][j+1] == '*') neighborCount[i][j]++;
      if (j > 0 && board[i][j-1] == '*') neighborCount[i][j]++;
      if (j < WIDTH-1 && board[i][j+1] == '*') neighborCount[i][j]++;
      if (i < HEIGHT-1 && j > 0 && board[i+1][j-1] == '*') neighborCount[i][j]++;
      if (i < HEIGHT-1 && board[i+1][j] == '*') neighborCount[i][j]++;
      if (i < HEIGHT-1 && j < WIDTH-1 && board[i+1][j+1] == '*') neighborCount[i][j]++;
    }
  }
}

// Update the game board to the next generation.
void updateBoard() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (board[i][j] == '*') {
        if (neighborCount[i][j] < 2 || neighborCount[i][j] > 3) {
          nextBoard[i][j] = ' ';
        } else {
          nextBoard[i][j] = '*';
        }
      } else {
        if (neighborCount[i][j] == 3) {
          nextBoard[i][j] = '*';
        } else {
          nextBoard[i][j] = ' ';
        }
      }
    }
  }
}

// Copy the next generation board to the current board.
void copyBoard() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = nextBoard[i][j];
    }
  }
}

// Run the game of life.
void runGame() {
  while (1) {
    countNeighbors();
    updateBoard();
    copyBoard();
    printBoard();
  }
}

// Main function.
int main() {
  initBoard();
  runGame();
  return 0;
}