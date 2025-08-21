//GEMINI-pro DATASET v1.0 Category: Game ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the game board dimensions
#define BOARD_WIDTH 10
#define BOARD_HEIGHT 10

// Define the player and computer symbols
#define PLAYER_SYMBOL 'X'
#define COMPUTER_SYMBOL 'O'

// Define the game states
#define GAME_STATE_PLAYING 0
#define GAME_STATE_PLAYER_WIN 1
#define GAME_STATE_COMPUTER_WIN 2
#define GAME_STATE_TIE 3

// Define the game board
char board[BOARD_HEIGHT][BOARD_WIDTH];

// Function to initialize the game board
void initBoard() {
  for (int i = 0; i < BOARD_HEIGHT; i++) {
    for (int j = 0; j < BOARD_WIDTH; j++) {
      board[i][j] = ' ';
    }
  }
}

// Function to print the game board
void printBoard() {
  printf("  ");
  for (int i = 0; i < BOARD_WIDTH; i++) {
    printf("%d ", i + 1);
  }
  printf("\n");

  for (int i = 0; i < BOARD_HEIGHT; i++) {
    printf("%d ", i + 1);
    for (int j = 0; j < BOARD_WIDTH; j++) {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }
}

// Function to check if the game is over
int checkGameOver() {
  // Check for player win
  for (int i = 0; i < BOARD_HEIGHT; i++) {
    for (int j = 0; j < BOARD_WIDTH; j++) {
      if (board[i][j] == PLAYER_SYMBOL) {
        // Check for horizontal win
        if (j + 4 < BOARD_WIDTH &&
            board[i][j + 1] == PLAYER_SYMBOL &&
            board[i][j + 2] == PLAYER_SYMBOL &&
            board[i][j + 3] == PLAYER_SYMBOL &&
            board[i][j + 4] == PLAYER_SYMBOL) {
          return GAME_STATE_PLAYER_WIN;
        }

        // Check for vertical win
        if (i + 4 < BOARD_HEIGHT &&
            board[i + 1][j] == PLAYER_SYMBOL &&
            board[i + 2][j] == PLAYER_SYMBOL &&
            board[i + 3][j] == PLAYER_SYMBOL &&
            board[i + 4][j] == PLAYER_SYMBOL) {
          return GAME_STATE_PLAYER_WIN;
        }

        // Check for diagonal win (top-left to bottom-right)
        if (i + 4 < BOARD_HEIGHT && j + 4 < BOARD_WIDTH &&
            board[i + 1][j + 1] == PLAYER_SYMBOL &&
            board[i + 2][j + 2] == PLAYER_SYMBOL &&
            board[i + 3][j + 3] == PLAYER_SYMBOL &&
            board[i + 4][j + 4] == PLAYER_SYMBOL) {
          return GAME_STATE_PLAYER_WIN;
        }

        // Check for diagonal win (bottom-left to top-right)
        if (i - 4 >= 0 && j + 4 < BOARD_WIDTH &&
            board[i - 1][j + 1] == PLAYER_SYMBOL &&
            board[i - 2][j + 2] == PLAYER_SYMBOL &&
            board[i - 3][j + 3] == PLAYER_SYMBOL &&
            board[i - 4][j + 4] == PLAYER_SYMBOL) {
          return GAME_STATE_PLAYER_WIN;
        }
      }
    }
  }

  // Check for computer win
  for (int i = 0; i < BOARD_HEIGHT; i++) {
    for (int j = 0; j < BOARD_WIDTH; j++) {
      if (board[i][j] == COMPUTER_SYMBOL) {
        // Check for horizontal win
        if (j + 4 < BOARD_WIDTH &&
            board[i][j + 1] == COMPUTER_SYMBOL &&
            board[i][j + 2] == COMPUTER_SYMBOL &&
            board[i][j + 3] == COMPUTER_SYMBOL &&
            board[i][j + 4] == COMPUTER_SYMBOL) {
          return GAME_STATE_COMPUTER_WIN;
        }

        // Check for vertical win
        if (i + 4 < BOARD_HEIGHT &&
            board[i + 1][j] == COMPUTER_SYMBOL &&
            board[i + 2][j] == COMPUTER_SYMBOL &&
            board[i + 3][j] == COMPUTER_SYMBOL &&
            board[i + 4][j] == COMPUTER_SYMBOL) {
          return GAME_STATE_COMPUTER_WIN;
        }

        // Check for diagonal win (top-left to bottom-right)
        if (i + 4 < BOARD_HEIGHT && j + 4 < BOARD_WIDTH &&
            board[i + 1][j + 1] == COMPUTER_SYMBOL &&
            board[i + 2][j + 2] == COMPUTER_SYMBOL &&
            board[i + 3][j + 3] == COMPUTER_SYMBOL &&
            board[i + 4][j + 4] == COMPUTER_SYMBOL) {
          return GAME_STATE_COMPUTER_WIN;
        }

        // Check for diagonal win (bottom-left to top-right)
        if (i - 4 >= 0 && j + 4 < BOARD_WIDTH &&
            board[i - 1][j + 1] == COMPUTER_SYMBOL &&
            board[i - 2][j + 2] == COMPUTER_SYMBOL &&
            board[i - 3][j + 3] == COMPUTER_SYMBOL &&
            board[i - 4][j + 4] == COMPUTER_SYMBOL) {
          return GAME_STATE_COMPUTER_WIN;
        }
      }
    }
  }

  // Check for tie
  int countEmptyCells = 0;
  for (int i = 0; i < BOARD_HEIGHT; i++) {
    for (int j = 0; j < BOARD_WIDTH; j++) {
      if (board[i][j] == ' ') {
        countEmptyCells++;
      }
    }
  }

  if (countEmptyCells == 0) {
    return GAME_STATE_TIE;
  }

  // Game is still playing
  return GAME_STATE_PLAYING;
}

// Function to get the player's move
int getPlayerMove() {
  int move;
  printf("Enter your move (1-%d): ", BOARD_WIDTH);
  scanf("%d", &move);
  return move - 1;
}

// Function to get the computer's move
int getComputerMove() {
  // TODO: Implement a computer move algorithm

  // Randomly generate a move
  srand(time(NULL));
  int move = rand() % BOARD_WIDTH;
  return move;
}

// Main game loop
int main() {
  int gameState = GAME_STATE_PLAYING;

  // Initialize the game board
  initBoard();

  // Print the game board
  printBoard();

  while (gameState == GAME_STATE_PLAYING) {
    // Get the player's move
    int move = getPlayerMove();

    // Place the player's symbol on the board
    board[0][move] = PLAYER_SYMBOL;

    // Print the game board
    printBoard();

    // Check if the game is over
    gameState = checkGameOver();

    // If the game is not over, get the computer's move
    if (gameState == GAME_STATE_PLAYING) {
      move = getComputerMove();

      // Place the computer's symbol on the board
      board[0][move] = COMPUTER_SYMBOL;

      // Print the game board
      printBoard();

      // Check if the game is over
      gameState = checkGameOver();
    }
  }

  // Print the final game state
  switch (gameState) {
    case GAME_STATE_PLAYER_WIN:
      printf("Player wins!\n");
      break;
    case GAME_STATE_COMPUTER_WIN:
      printf("Computer wins!\n");
      break;
    case GAME_STATE_TIE:
      printf("Tie game!\n");
      break;
  }

  return 0;
}