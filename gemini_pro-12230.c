//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define ROWS 5
#define COLS 5
#define BINGO_COUNT 5

// Function prototypes
void init_board(int board[ROWS][COLS]);
void display_board(int board[ROWS][COLS]);
void mark_number(int board[ROWS][COLS], int number);
int check_bingo(int board[ROWS][COLS]);
void get_random_number(int *number);

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Create the bingo board
  int board[ROWS][COLS];
  init_board(board);

  // Display the bingo board
  display_board(board);

  // Get random numbers and mark them on the board
  int number;
  for (int i = 0; i < BINGO_COUNT * BINGO_COUNT; i++) {
    get_random_number(&number);
    mark_number(board, number);

    // Check for bingo
    if (check_bingo(board)) {
      printf("BINGO!\n");
      break;
    }

    // Display the bingo board
    display_board(board);
  }

  return 0;
}

// Initialize the bingo board with random numbers
void init_board(int board[ROWS][COLS]) {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      board[i][j] = (rand() % 15) + 1;
    }
  }
}

// Display the bingo board
void display_board(int board[ROWS][COLS]) {
  printf("\n");
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      printf("%2d ", board[i][j]);
    }
    printf("\n");
  }
  printf("\n");
}

// Mark the given number on the bingo board
void mark_number(int board[ROWS][COLS], int number) {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      if (board[i][j] == number) {
        board[i][j] = -1;
      }
    }
  }
}

// Check for bingo
int check_bingo(int board[ROWS][COLS]) {
  // Check rows
  for (int i = 0; i < ROWS; i++) {
    int count = 0;
    for (int j = 0; j < COLS; j++) {
      if (board[i][j] == -1) {
        count++;
      }
    }
    if (count == COLS) {
      return 1;
    }
  }

  // Check columns
  for (int i = 0; i < COLS; i++) {
    int count = 0;
    for (int j = 0; j < ROWS; j++) {
      if (board[j][i] == -1) {
        count++;
      }
    }
    if (count == ROWS) {
      return 1;
    }
  }

  // Check diagonals
  int count1 = 0;
  for (int i = 0; i < ROWS; i++) {
    if (board[i][i] == -1) {
      count1++;
    }
  }
  if (count1 == ROWS) {
    return 1;
  }

  int count2 = 0;
  for (int i = 0; i < ROWS; i++) {
    if (board[i][ROWS - i - 1] == -1) {
      count2++;
    }
  }
  if (count2 == ROWS) {
    return 1;
  }

  return 0;
}

// Get a random number between 1 and 15
void get_random_number(int *number) {
  *number = (rand() % 15) + 1;
}