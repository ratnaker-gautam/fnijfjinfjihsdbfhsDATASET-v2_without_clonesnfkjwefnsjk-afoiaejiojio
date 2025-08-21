//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants and definitions
#define SIZE 5
#define WINNING_SCORE 100

// Function prototypes
void displayBoard(int board[][SIZE]);
void populateBoard(int board[][SIZE]);
int scanForWinningMove(int board[][SIZE], int player);
int makeMove(int board[][SIZE], int player);
int checkWinner(int board[][SIZE]);
void declareWinner(int winner);

// Global variables
int board[SIZE][SIZE];
int player1Score = 0;
int player2Score = 0;
int currentPlayer = 1;

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Populate the board with random numbers
  populateBoard(board);

  // Display the board
  displayBoard(board);

  // Play the game
  while (player1Score < WINNING_SCORE && player2Score < WINNING_SCORE) {
    // Get the player's move
    int move = makeMove(board, currentPlayer);

    // Check for a winning move
    int winner = scanForWinningMove(board, currentPlayer);

    // If there is a winning move, declare the winner and exit the game
    if (winner != 0) {
      declareWinner(winner);
      exit(0);
    }

    // Update the board
    board[move / SIZE][move % SIZE] = currentPlayer;

    // Display the board
    displayBoard(board);

    // Switch to the other player
    currentPlayer = 3 - currentPlayer;
  }

  // If neither player has won, declare a draw
  printf("It's a draw!\n");

  return 0;
}

// Display the board
void displayBoard(int board[][SIZE]) {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }
}

// Populate the board with random numbers
void populateBoard(int board[][SIZE]) {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      board[i][j] = rand() % 10;
    }
  }
}

// Scan for a winning move
int scanForWinningMove(int board[][SIZE], int player) {
  // Check rows
  for (int i = 0; i < SIZE; i++) {
    if (board[i][0] == player && board[i][1] == player && board[i][2] == player && board[i][3] == player && board[i][4] == player) {
      return player;
    }
  }

  // Check columns
  for (int j = 0; j < SIZE; j++) {
    if (board[0][j] == player && board[1][j] == player && board[2][j] == player && board[3][j] == player && board[4][j] == player) {
      return player;
    }
  }

  // Check diagonals
  if (board[0][0] == player && board[1][1] == player && board[2][2] == player && board[3][3] == player && board[4][4] == player) {
    return player;
  }
  if (board[0][4] == player && board[1][3] == player && board[2][2] == player && board[3][1] == player && board[4][0] == player) {
    return player;
  }

  // No winning move found
  return 0;
}

// Make a move
int makeMove(int board[][SIZE], int player) {
  int move;

  do {
    printf("Player %d, enter your move (0-24): ", player);
    scanf("%d", &move);
  } while (move < 0 || move > 24 || board[move / SIZE][move % SIZE] != 0);

  return move;
}

// Check for a winner
int checkWinner(int board[][SIZE]) {
  // Check rows
  for (int i = 0; i < SIZE; i++) {
    if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][2] == board[i][3] && board[i][3] == board[i][4]) {
      return board[i][0];
    }
  }

  // Check columns
  for (int j = 0; j < SIZE; j++) {
    if (board[0][j] == board[1][j] && board[1][j] == board[2][j] && board[2][j] == board[3][j] && board[3][j] == board[4][j]) {
      return board[0][j];
    }
  }

  // Check diagonals
  if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[2][2] == board[3][3] && board[3][3] == board[4][4]) {
    return board[0][0];
  }
  if (board[0][4] == board[1][3] && board[1][3] == board[2][2] && board[2][2] == board[3][1] && board[3][1] == board[4][0]) {
    return board[0][4];
  }

  // No winner yet
  return 0;
}

// Declare the winner
void declareWinner(int winner) {
  if (winner == 1) {
    printf("Player 1 wins!\n");
  } else if (winner == 2) {
    printf("Player 2 wins!\n");
  }
}