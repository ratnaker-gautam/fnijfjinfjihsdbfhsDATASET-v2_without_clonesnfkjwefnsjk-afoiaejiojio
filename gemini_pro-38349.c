//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 6
#define NUM_COLS 7
#define NUM_TO_WIN 4

char board[NUM_ROWS][NUM_COLS];
int current_player;

void print_board() {
  printf("  1 2 3 4 5 6 7\n");
  for (int i = 0; i < NUM_ROWS; i++) {
    printf("%d ", i + 1);
    for (int j = 0; j < NUM_COLS; j++) {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }
}

int check_win() {
  // Check for horizontal wins
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS - NUM_TO_WIN + 1; j++) {
      int count = 0;
      for (int k = 0; k < NUM_TO_WIN; k++) {
        if (board[i][j + k] == current_player) {
          count++;
        }
      }
      if (count == NUM_TO_WIN) {
        return 1;
      }
    }
  }

  // Check for vertical wins
  for (int j = 0; j < NUM_COLS; j++) {
    for (int i = 0; i < NUM_ROWS - NUM_TO_WIN + 1; i++) {
      int count = 0;
      for (int k = 0; k < NUM_TO_WIN; k++) {
        if (board[i + k][j] == current_player) {
          count++;
        }
      }
      if (count == NUM_TO_WIN) {
        return 1;
      }
    }
  }

  // Check for diagonal wins (top-left to bottom-right)
  for (int i = 0; i < NUM_ROWS - NUM_TO_WIN + 1; i++) {
    for (int j = 0; j < NUM_COLS - NUM_TO_WIN + 1; j++) {
      int count = 0;
      for (int k = 0; k < NUM_TO_WIN; k++) {
        if (board[i + k][j + k] == current_player) {
          count++;
        }
      }
      if (count == NUM_TO_WIN) {
        return 1;
      }
    }
  }

  // Check for diagonal wins (bottom-left to top-right)
  for (int i = NUM_ROWS - 1; i >= NUM_TO_WIN - 1; i--) {
    for (int j = 0; j < NUM_COLS - NUM_TO_WIN + 1; j++) {
      int count = 0;
      for (int k = 0; k < NUM_TO_WIN; k++) {
        if (board[i - k][j + k] == current_player) {
          count++;
        }
      }
      if (count == NUM_TO_WIN) {
        return 1;
      }
    }
  }

  return 0;
}

int main() {
  // Initialize the board
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      board[i][j] = ' ';
    }
  }

  // Set the current player to 1
  current_player = 1;

  // Main game loop
  while (1) {
    // Print the board
    print_board();

    // Get the player's move
    int column;
    printf("Player %d, enter a column (1-7): ", current_player);
    scanf("%d", &column);

    // Place the player's piece in the board
    for (int i = NUM_ROWS - 1; i >= 0; i--) {
      if (board[i][column - 1] == ' ') {
        board[i][column - 1] = current_player;
        break;
      }
    }

    // Check if the player has won
    if (check_win()) {
      printf("Player %d wins!\n", current_player);
      break;
    }

    // Switch to the other player
    current_player = 3 - current_player;
  }

  return 0;
}