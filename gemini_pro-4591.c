//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the game board size
#define BOARD_SIZE 5

// Define the player's symbol
#define PLAYER_SYMBOL 'X'

// Define the computer's symbol
#define COMPUTER_SYMBOL 'O'

// Define the empty cell symbol
#define EMPTY_SYMBOL ' '

// Create the game board
char board[BOARD_SIZE][BOARD_SIZE];

// Function to initialize the game board
void initBoard() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = EMPTY_SYMBOL;
    }
  }
}

// Function to print the game board
void printBoard() {
  printf("\n");
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }
  printf("\n");
}

// Function to get the player's move
int getPlayerMove() {
  int move;
  printf("Enter your move (1-9): ");
  scanf("%d", &move);
  return move;
}

// Function to get the computer's move
int getComputerMove() {
  // Generate a random move
  int move = rand() % 9 + 1;

  // Check if the move is valid
  while (board[move / BOARD_SIZE][move % BOARD_SIZE] != EMPTY_SYMBOL) {
    move = rand() % 9 + 1;
  }

  return move;
}

// Function to check if the game is over
int isGameOver() {
  // Check if there is a winner
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][0] != EMPTY_SYMBOL && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
      return 1;
    }
    if (board[0][i] != EMPTY_SYMBOL && board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
      return 1;
    }
  }

  if (board[0][0] != EMPTY_SYMBOL && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
    return 1;
  }
  if (board[0][2] != EMPTY_SYMBOL && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
    return 1;
  }

  // Check if there is a tie
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == EMPTY_SYMBOL) {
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

  // Print the game board
  printBoard();

  // Loop until the game is over
  while (isGameOver() == 0) {
    // Get the player's move
    int move = getPlayerMove();

    // Update the game board
    board[move / BOARD_SIZE][move % BOARD_SIZE] = PLAYER_SYMBOL;

    // Print the game board
    printBoard();

    // Check if the game is over
    if (isGameOver() == 1) {
      printf("You win!\n");
      break;
    }

    // Get the computer's move
    move = getComputerMove();

    // Update the game board
    board[move / BOARD_SIZE][move % BOARD_SIZE] = COMPUTER_SYMBOL;

    // Print the game board
    printBoard();

    // Check if the game is over
    if (isGameOver() == 1) {
      printf("You lose!\n");
      break;
    }
  }

  // Check if there is a tie
  if (isGameOver() == 2) {
    printf("Tie!\n");
  }
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Play the game
  playGame();

  return 0;
}