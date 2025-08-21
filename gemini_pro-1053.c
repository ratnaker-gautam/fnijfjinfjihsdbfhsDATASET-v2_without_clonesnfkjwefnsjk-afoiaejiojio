//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of rows and columns in the table
#define ROWS 4
#define COLS 4

// Define the different states of a cell
#define EMPTY 0
#define FILLED 1
#define FLIPPED 2

// Define the different game states
#define PLAYING 0
#define WON 1
#define LOST 2

// Create a 2D array to represent the table
int table[ROWS][COLS];

// Create a function to initialize the table
void initTable() {
  // Set all cells to EMPTY
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      table[i][j] = EMPTY;
    }
  }
}

// Create a function to print the table
void printTable() {
  // Print the top border
  printf("+---+---+---+---+\n");

  // Print each row
  for (int i = 0; i < ROWS; i++) {
    printf("|");
    for (int j = 0; j < COLS; j++) {
      // Print the cell
      switch (table[i][j]) {
        case EMPTY:
          printf("   ");
          break;
        case FILLED:
          printf(" X ");
          break;
        case FLIPPED:
          printf(" O ");
          break;
      }
      printf("|");
    }
    printf("\n");
    printf("+---+---+---+---+\n");
  }
}

// Create a function to flip a cell
void flipCell(int row, int col) {
  // Check if the cell is valid
  if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
    return;
  }

  // Check if the cell is empty
  if (table[row][col] == EMPTY) {
    // Flip the cell
    table[row][col] = FILLED;
  } else {
    // Flip the cell and all adjacent cells
    table[row][col] = FLIPPED;
    flipCell(row - 1, col);
    flipCell(row + 1, col);
    flipCell(row, col - 1);
    flipCell(row, col + 1);
  }
}

// Create a function to check if the game is won
int isWon() {
  // Check if all cells are filled
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      if (table[i][j] == EMPTY) {
        return 0;
      }
    }
  }

  // Check if all cells are flipped
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      if (table[i][j] == FILLED) {
        return 0;
      }
    }
  }

  // The game is won
  return 1;
}

// Create a function to check if the game is lost
int isLost() {
  // Check if there are no more empty cells
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      if (table[i][j] == EMPTY) {
        return 0;
      }
    }
  }

  // Check if there are no more adjacent cells that can be flipped
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      if (table[i][j] == FILLED) {
        if (table[i - 1][j] == EMPTY || table[i + 1][j] == EMPTY || table[i][j - 1] == EMPTY || table[i][j + 1] == EMPTY) {
          return 0;
        }
      }
    }
  }

  // The game is lost
  return 1;
}

// Create a function to play the game
void playGame() {
  // Initialize the table
  initTable();

  // Print the table
  printTable();

  // Get the player's move
  int row, col;
  printf("Enter your move (row, col): ");
  scanf("%d %d", &row, &col);

  // Flip the cell
  flipCell(row, col);

  // Print the table
  printTable();

  // Check if the game is won or lost
  int gameState = PLAYING;
  if (isWon()) {
    gameState = WON;
  } else if (isLost()) {
    gameState = LOST;
  }

  // Print the game state
  switch (gameState) {
    case WON:
      printf("You win!\n");
      break;
    case LOST:
      printf("You lose!\n");
      break;
    case PLAYING:
      printf("Keep playing!\n");
      break;
  }
}

int main() {
  // Play the game
  playGame();

  return 0;
}