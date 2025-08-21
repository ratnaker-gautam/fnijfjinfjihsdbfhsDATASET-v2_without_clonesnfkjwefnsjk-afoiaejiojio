//Falcon2-11B DATASET v1.0 Category: Table Game ; Style: beginner-friendly
#include <stdio.h>
#include <stdbool.h>

#define BOARD_SIZE 3
#define NUM_PLAYERS 2

// Define the board
int board[BOARD_SIZE][BOARD_SIZE] = {
  {0, 0, 0},
  {0, 0, 0},
  {0, 0, 0}
};

// Define a function to print the board
void printBoard() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }
}

// Define a function to check if a cell is empty
bool isEmpty(int i, int j) {
  return board[i][j] == 0;
}

// Define a function to check if a player has won
bool hasWon(int player) {
  // Check rows
  for (int i = 0; i < BOARD_SIZE; i++) {
    bool won = true;
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j]!= player) {
        won = false;
        break;
      }
    }
    if (won) {
      return true;
    }
  }

  // Check columns
  for (int i = 0; i < BOARD_SIZE; i++) {
    bool won = true;
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[j][i]!= player) {
        won = false;
        break;
      }
    }
    if (won) {
      return true;
    }
  }

  // Check diagonals
  bool won = true;
  for (int i = 0; i < BOARD_SIZE && won; i++) {
    for (int j = 0; j < BOARD_SIZE && won; j++) {
      if (board[i][j]!= player) {
        won = false;
        break;
      }
    }
  }

  if (won) {
    return true;
  }

  return false;
}

// Define a function to get the player's move
int getMove() {
  int move;
  printf("Enter your move (row, column): ");
  scanf("%d", &move);
  return move;
}

// Define a function to handle a player's turn
void playerTurn(int player) {
  int row, col;
  printf("Player %d's turn.\n", player + 1);
  row = getMove();
  col = getMove();
  if (isEmpty(row, col)) {
    board[row][col] = player;
    printBoard();
  } else {
    printf("Invalid move. Try again.\n");
  }
}

// Define a function to check if the game is over
bool isGameOver() {
  for (int i = 0; i < NUM_PLAYERS; i++) {
    if (hasWon(i + 1)) {
      printf("Player %d has won!\n", i + 1);
      return true;
    }
  }

  if (isEmpty(0, 0) && isEmpty(0, 1) && isEmpty(0, 2)) {
    printf("It's a tie!\n");
    return true;
  }

  return false;
}

// Define the main function
int main() {
  srand(time(NULL)); // Seed the random number generator

  // Print the initial board
  printf("Initial board:\n");
  printBoard();

  // Play the game
  int player = 1;
  while (!isGameOver()) {
    playerTurn(player);
    player++;
    if (player >= NUM_PLAYERS) {
      player = 1;
    }
  }

  return 0;
}