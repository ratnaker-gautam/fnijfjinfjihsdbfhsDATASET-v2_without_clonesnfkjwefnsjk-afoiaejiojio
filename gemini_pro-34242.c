//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 5
#define NUM_COLS 5
#define NUM_CALLS 75

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Create the bingo board
  int board[NUM_ROWS][NUM_COLS];
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      board[i][j] = 0;
    }
  }

  // Generate the random numbers
  int numbers[NUM_CALLS];
  for (int i = 0; i < NUM_CALLS; i++) {
    numbers[i] = rand() % (NUM_ROWS * NUM_COLS) + 1;
  }

  // Call the numbers
  int called[NUM_CALLS];
  for (int i = 0; i < NUM_CALLS; i++) {
    called[i] = 0;
  }

  // Play the game
  int winning_row = -1;
  int winning_col = -1;
  int winning_num = -1;
  for (int i = 0; i < NUM_CALLS; i++) {
    // Mark the number as called
    called[numbers[i] - 1] = 1;

    // Check if the board has a winning row
    for (int j = 0; j < NUM_ROWS; j++) {
      int count = 0;
      for (int k = 0; k < NUM_COLS; k++) {
        if (called[board[j][k] - 1]) {
          count++;
        }
      }
      if (count == NUM_COLS) {
        winning_row = j;
        winning_num = numbers[i];
        break;
      }
    }

    // Check if the board has a winning column
    for (int j = 0; j < NUM_COLS; j++) {
      int count = 0;
      for (int k = 0; k < NUM_ROWS; k++) {
        if (called[board[k][j] - 1]) {
          count++;
        }
      }
      if (count == NUM_ROWS) {
        winning_col = j;
        winning_num = numbers[i];
        break;
      }
    }

    // Check if the board has a winning diagonal
    if (called[board[0][0] - 1] && called[board[1][1] - 1] && called[board[2][2] - 1] && called[board[3][3] - 1] && called[board[4][4] - 1]) {
      winning_row = 0;
      winning_col = 0;
      winning_num = numbers[i];
    } else if (called[board[0][4] - 1] && called[board[1][3] - 1] && called[board[2][2] - 1] && called[board[3][1] - 1] && called[board[4][0] - 1]) {
      winning_row = 0;
      winning_col = 4;
      winning_num = numbers[i];
    }

    // If there is a winner, print the winning message and exit the game
    if (winning_row != -1 && winning_col != -1) {
      printf("Player %d wins with number %d!\n", winning_row + 1, winning_num);
      break;
    }
  }

  // If there is no winner, print a message saying so
  if (winning_row == -1 && winning_col == -1) {
    printf("No winner!\n");
  }

  return 0;
}