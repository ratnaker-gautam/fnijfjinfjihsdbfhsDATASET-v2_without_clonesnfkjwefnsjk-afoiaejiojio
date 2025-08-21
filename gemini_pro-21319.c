//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Table game settings
#define NUM_ROWS 6
#define NUM_COLS 7
#define NUM_TO_WIN 4

// Player types
#define PLAYER_ONE 1
#define PLAYER_TWO 2

// Game board
char board[NUM_ROWS][NUM_COLS];

// Function to initialize the game board
void initializeBoard() {
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      board[i][j] = ' ';
    }
  }
}

// Function to print the game board
void printBoard() {
  printf("\n");
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      printf("| %c ", board[i][j]);
    }
    printf("|\n");
  }
  printf("\n");
}

// Function to get the next move from a player
int getNextMove(int player) {
  int move;
  do {
    printf("Player %d, enter your move (1-%d): ", player, NUM_COLS);
    scanf("%d", &move);
  } while (move < 1 || move > NUM_COLS || board[0][move - 1] != ' ');
  return move - 1;
}

// Function to drop a piece on the game board
void dropPiece(int col, int player) {
  for (int i = NUM_ROWS - 1; i >= 0; i--) {
    if (board[i][col] == ' ') {
      board[i][col] = player == PLAYER_ONE ? 'X' : 'O';
      break;
    }
  }
}

// Function to check if there is a winner
int checkWinner() {
  // Check for horizontal wins
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS - NUM_TO_WIN + 1; j++) {
      if (board[i][j] != ' ') {
        int count = 1;
        for (int k = 1; k < NUM_TO_WIN; k++) {
          if (board[i][j + k] == board[i][j]) {
            count++;
          } else {
            break;
          }
        }
        if (count == NUM_TO_WIN) {
          return board[i][j] == 'X' ? PLAYER_ONE : PLAYER_TWO;
        }
      }
    }
  }

  // Check for vertical wins
  for (int i = 0; i < NUM_ROWS - NUM_TO_WIN + 1; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      if (board[i][j] != ' ') {
        int count = 1;
        for (int k = 1; k < NUM_TO_WIN; k++) {
          if (board[i + k][j] == board[i][j]) {
            count++;
          } else {
            break;
          }
        }
        if (count == NUM_TO_WIN) {
          return board[i][j] == 'X' ? PLAYER_ONE : PLAYER_TWO;
        }
      }
    }
  }

  // Check for diagonal wins (top-left to bottom-right)
  for (int i = 0; i < NUM_ROWS - NUM_TO_WIN + 1; i++) {
    for (int j = 0; j < NUM_COLS - NUM_TO_WIN + 1; j++) {
      if (board[i][j] != ' ') {
        int count = 1;
        for (int k = 1; k < NUM_TO_WIN; k++) {
          if (board[i + k][j + k] == board[i][j]) {
            count++;
          } else {
            break;
          }
        }
        if (count == NUM_TO_WIN) {
          return board[i][j] == 'X' ? PLAYER_ONE : PLAYER_TWO;
        }
      }
    }
  }

  // Check for diagonal wins (bottom-left to top-right)
  for (int i = NUM_ROWS - 1; i >= NUM_TO_WIN - 1; i--) {
    for (int j = 0; j < NUM_COLS - NUM_TO_WIN + 1; j++) {
      if (board[i][j] != ' ') {
        int count = 1;
        for (int k = 1; k < NUM_TO_WIN; k++) {
          if (board[i - k][j + k] == board[i][j]) {
            count++;
          } else {
            break;
          }
        }
        if (count == NUM_TO_WIN) {
          return board[i][j] == 'X' ? PLAYER_ONE : PLAYER_TWO;
        }
      }
    }
  }

  return 0;
}

// Function to play the game
void playGame() {
  int player = PLAYER_ONE;
  int winner = 0;

  initializeBoard();
  printBoard();

  while (winner == 0) {
    int move = getNextMove(player);
    dropPiece(move, player);
    printBoard();
    winner = checkWinner();
    player = player == PLAYER_ONE ? PLAYER_TWO : PLAYER_ONE;
  }

  if (winner == PLAYER_ONE) {
    printf("Player One wins!\n");
  } else if (winner == PLAYER_TWO) {
    printf("Player Two wins!\n");
  } else {
    printf("Tie game!\n");
  }
}

int main() {
  srand(time(NULL));
  playGame();
  return 0;
}