//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the game board
#define ROWS 6
#define COLUMNS 7
char board[ROWS][COLUMNS];

// Define the player symbols
#define PLAYER1 'X'
#define PLAYER2 'O'

// Define the game states
#define GAME_NOT_STARTED 0
#define GAME_IN_PROGRESS 1
#define GAME_OVER 2

// Define the winning combinations
int winningCombinations[8][3] = {
  {0, 1, 2},
  {3, 4, 5},
  {6, 7, 8},
  {0, 3, 6},
  {1, 4, 7},
  {2, 5, 8},
  {0, 4, 8},
  {2, 4, 6}
};

// Function to initialize the game board
void initBoard() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLUMNS; j++) {
      board[i][j] = ' ';
    }
  }
}

// Function to print the game board
void printBoard() {
  printf("\n");
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLUMNS; j++) {
      printf("| %c ", board[i][j]);
    }
    printf("|\n");
  }
  printf("\n");
}

// Function to get the next move from the player
int getNextMove(char player) {
  int move;
  do {
    printf("Player %c, enter your move (1-7): ", player);
    scanf("%d", &move);
  } while (move < 1 || move > 7 || board[0][move - 1] != ' ');
  return move - 1;
}

// Function to check if the game is over
int isGameOver() {
  // Check for a win
  for (int i = 0; i < 8; i++) {
    if (board[winningCombinations[i][0]][winningCombinations[i][1]] == board[winningCombinations[i][1]][winningCombinations[i][2]] &&
        board[winningCombinations[i][1]][winningCombinations[i][2]] == board[winningCombinations[i][2]][winningCombinations[i][0]] &&
        board[winningCombinations[i][0]][winningCombinations[i][1]] != ' ') {
      return 1;
    }
  }

  // Check for a tie
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLUMNS; j++) {
      if (board[i][j] == ' ') {
        return 0;
      }
    }
  }

  return 2;
}

// Function to play the game
void playGame() {
  // Initialize the game board
  initBoard();

  // Set the game state to in progress
  int gameState = GAME_IN_PROGRESS;

  // While the game is in progress
  while (gameState == GAME_IN_PROGRESS) {
    // Get the next move from player 1
    int move = getNextMove(PLAYER1);

    // Place the player 1 symbol on the board
    board[0][move] = PLAYER1;

    // Print the game board
    printBoard();

    // Check if the game is over
    gameState = isGameOver();

    // If the game is over, break out of the loop
    if (gameState != GAME_IN_PROGRESS) {
      break;
    }

    // Get the next move from player 2
    move = getNextMove(PLAYER2);

    // Place the player 2 symbol on the board
    board[0][move] = PLAYER2;

    // Print the game board
    printBoard();

    // Check if the game is over
    gameState = isGameOver();
  }

  // Print the game over message
  if (gameState == GAME_NOT_STARTED) {
    printf("Game not started.\n");
  } else if (gameState == GAME_OVER) {
    printf("Game over.\n");
  } else if (gameState == GAME_IN_PROGRESS) {
    printf("Game in progress.\n");
  }
}

// Main function
int main() {
  // Set the random seed
  srand(time(NULL));

  // Play the game
  playGame();

  return 0;
}