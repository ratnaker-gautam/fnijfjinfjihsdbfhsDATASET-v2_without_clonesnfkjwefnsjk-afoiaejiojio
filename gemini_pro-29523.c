//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 3

// The board is represented as a 2D array of characters.
char board[BOARD_SIZE][BOARD_SIZE];

// The player's symbol is 'X'.
const char PLAYER_SYMBOL = 'X';

// The AI's symbol is 'O'.
const char AI_SYMBOL = 'O';

// The empty cell is represented by a space character.
const char EMPTY_CELL = ' ';

// Function to initialize the board.
void initializeBoard() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = EMPTY_CELL;
    }
  }
}

// Function to print the board.
void printBoard() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }
}

// Function to check if the game is over.
int isGameOver() {
  // Check if there is a winner.
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][0] != EMPTY_CELL && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
      return 1;
    }
    if (board[0][i] != EMPTY_CELL && board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
      return 1;
    }
  }

  if (board[0][0] != EMPTY_CELL && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
    return 1;
  }
  if (board[0][2] != EMPTY_CELL && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
    return 1;
  }

  // Check if there is a tie.
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == EMPTY_CELL) {
        return 0;
      }
    }
  }

  return 1;
}

// Function to get the next move of the player.
int getPlayerMove() {
  int move;

  printf("Enter your move (1-9): ");
  scanf("%d", &move);

  return move;
}

// Function to get the next move of the AI.
int getAIMove() {
  // The AI uses a simple algorithm to choose the next move.
  // It first checks if there is a winning move available.
  // If there is, it takes that move.
  // If there is no winning move available, it checks if there is a blocking move available.
  // If there is, it takes that move.
  // If there is no winning or blocking move available, it takes a random move.

  // Check for a winning move.
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == EMPTY_CELL) {
        board[i][j] = AI_SYMBOL;
        if (isGameOver()) {
          board[i][j] = EMPTY_CELL;
          return (i * 3) + j + 1;
        }
        board[i][j] = EMPTY_CELL;
      }
    }
  }

  // Check for a blocking move.
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == EMPTY_CELL) {
        board[i][j] = PLAYER_SYMBOL;
        if (isGameOver()) {
          board[i][j] = EMPTY_CELL;
          return (i * 3) + j + 1;
        }
        board[i][j] = EMPTY_CELL;
      }
    }
  }

  // Take a random move.
  while (1) {
    int move = rand() % 9 + 1;
    int i = (move - 1) / 3;
    int j = (move - 1) % 3;
    if (board[i][j] == EMPTY_CELL) {
      return move;
    }
  }
}

// Function to play the game.
void playGame() {
  // Initialize the board.
  initializeBoard();

  // Print the board.
  printBoard();

  // While the game is not over.
  while (!isGameOver()) {
    // Get the next move of the player.
    int move = getPlayerMove();

    // Check if the move is valid.
    if (move < 1 || move > 9 || board[(move - 1) / 3][(move - 1) % 3] != EMPTY_CELL) {
      printf("Invalid move. Try again.\n");
      continue;
    }

    // Make the move.
    board[(move - 1) / 3][(move - 1) % 3] = PLAYER_SYMBOL;

    // Print the board.
    printBoard();

    // Check if the game is over.
    if (isGameOver()) {
      break;
    }

    // Get the next move of the AI.
    move = getAIMove();

    // Make the move.
    board[(move - 1) / 3][(move - 1) % 3] = AI_SYMBOL;

    // Print the board.
    printBoard();
  }

  // Check who won the game.
  if (isGameOver()) {
    printf("Game over! ");
    if (board[0][0] == board[0][1] && board[0][1] == board[0][2] && board[0][0] != EMPTY_CELL) {
      printf("%c wins!\n", board[0][0]);
    } else if (board[1][0] == board[1][1] && board[1][1] == board[1][2] && board[1][0] != EMPTY_CELL) {
      printf("%c wins!\n", board[1][0]);
    } else if (board[2][0] == board[2][1] && board[2][1] == board[2][2] && board[2][0] != EMPTY_CELL) {
      printf("%c wins!\n", board[2][0]);
    } else if (board[0][0] == board[1][0] && board[1][0] == board[2][0] && board[0][0] != EMPTY_CELL) {
      printf("%c wins!\n", board[0][0]);
    } else if (board[0][1] == board[1][1] && board[1][1] == board[2][1] && board[0][1] != EMPTY_CELL) {
      printf("%c wins!\n", board[0][1]);
    } else if (board[0][2] == board[1][2] && board[1][2] == board[2][2] && board[0][2] != EMPTY_CELL) {
      printf("%c wins!\n", board[0][2]);
    } else if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != EMPTY_CELL) {
      printf("%c wins!\n", board[0][0]);
    } else if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != EMPTY_CELL) {
      printf("%c wins!\n", board[0][2]);
    } else {
      printf("Tie!\n");
    }
  }
}

// Main function.
int main() {
  // Seed the random number generator.
  srand(time(NULL));

  // Play the game.
  playGame();

  return 0;
}