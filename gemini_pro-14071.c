//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 5
#define NUM_TURNS 50

// The board is represented as a 2D array of characters.
char board[BOARD_SIZE][BOARD_SIZE];

// Function to print the board.
void print_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }
}

// Function to place a random character on the board.
void place_random_character() {
  int i = rand() % BOARD_SIZE;
  int j = rand() % BOARD_SIZE;

  // Make sure the cell is empty before placing a character.
  while (board[i][j] != ' ') {
    i = rand() % BOARD_SIZE;
    j = rand() % BOARD_SIZE;
  }

  // Place a random character on the cell.
  board[i][j] = (rand() % 26) + 'a';
}

// Function to check if the player has won.
int check_for_win() {
  // Check for horizontal wins.
  for (int i = 0; i < BOARD_SIZE; i++) {
    char c = board[i][0];
    int count = 0;
    for (int j = 1; j < BOARD_SIZE; j++) {
      if (board[i][j] == c) {
        count++;
      } else {
        break;
      }
    }
    if (count == BOARD_SIZE - 1) {
      return 1;
    }
  }

  // Check for vertical wins.
  for (int j = 0; j < BOARD_SIZE; j++) {
    char c = board[0][j];
    int count = 0;
    for (int i = 1; i < BOARD_SIZE; i++) {
      if (board[i][j] == c) {
        count++;
      } else {
        break;
      }
    }
    if (count == BOARD_SIZE - 1) {
      return 1;
    }
  }

  // Check for diagonal wins.
  char c = board[0][0];
  int count = 0;
  for (int i = 1; i < BOARD_SIZE; i++) {
    if (board[i][i] == c) {
      count++;
    } else {
      break;
    }
  }
  if (count == BOARD_SIZE - 1) {
    return 1;
  }

  c = board[0][BOARD_SIZE - 1];
  count = 0;
  for (int i = 1; i < BOARD_SIZE; i++) {
    if (board[i][BOARD_SIZE - 1 - i] == c) {
      count++;
    } else {
      break;
    }
  }
  if (count == BOARD_SIZE - 1) {
    return 1;
  }

  // No win yet.
  return 0;
}

int main() {
  // Initialize the random number generator.
  srand(time(NULL));

  // Place random characters on the board.
  for (int i = 0; i < NUM_TURNS; i++) {
    place_random_character();
  }

  // Print the board.
  print_board();

  // Check if the player has won.
  if (check_for_win()) {
    printf("Congratulations! You won!\n");
  } else {
    printf("Sorry, you lost.\n");
  }

  return 0;
}