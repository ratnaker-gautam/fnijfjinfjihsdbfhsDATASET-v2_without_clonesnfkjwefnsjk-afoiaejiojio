//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define BOARD_SIZE 3
#define PLAYER_X 'X'
#define PLAYER_O 'O'
#define EMPTY ' '

// Global variables to track the game state
char board[BOARD_SIZE][BOARD_SIZE];
char currentPlayer = PLAYER_X;
bool gameOver = false;
int numMoves = 0;

// Function prototypes
void printBoard();
int checkWin();
void makeMove(int row, int col);
void makeAIMove();
int evaluateBoard();
int minimax(int depth, bool maximizingPlayer);
void swapPlayers();

// Main function
int main() {
  // Initialize the game board
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = EMPTY;
    }
  }

  // Game loop
  while (!gameOver) {
    // Print the board
    printBoard();

    // Get the player's move
    if (currentPlayer == PLAYER_X) {
      printf("Player X's turn: ");
      int row, col;
      scanf("%d %d", &row, &col);
      makeMove(row, col);
    } else {
      // AI's turn
      makeAIMove();
    }

    // Check if the game is over
    int winStatus = checkWin();
    if (winStatus == 1) {
      printf("Player X wins!\n");
      gameOver = true;
    } else if (winStatus == 2) {
      printf("Player O wins!\n");
      gameOver = true;
    } else if (numMoves == BOARD_SIZE * BOARD_SIZE) {
      printf("Tie game!\n");
      gameOver = true;
    }

    // Swap players
    swapPlayers();
  }

  return 0;
}

// Function to print the game board
void printBoard() {
  printf("\n");
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("| %c ", board[i][j]);
    }
    printf("|\n");
  }
  printf("\n");
}

// Function to check if the game is over and return the winner
int checkWin() {
  // Check for horizontal wins
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][0] != EMPTY && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
      return board[i][0] == PLAYER_X ? 1 : 2;
    }
  }

  // Check for vertical wins
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[0][i] != EMPTY && board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
      return board[0][i] == PLAYER_X ? 1 : 2;
    }
  }

  // Check for diagonal wins
  if (board[0][0] != EMPTY && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
    return board[0][0] == PLAYER_X ? 1 : 2;
  }
  if (board[0][2] != EMPTY && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
    return board[0][2] == PLAYER_X ? 1 : 2;
  }

  // No win yet
  return 0;
}

// Function to make a move on the game board
void makeMove(int row, int col) {
  if (row < 0 || row >= BOARD_SIZE || col < 0 || col >= BOARD_SIZE || board[row][col] != EMPTY) {
    printf("Invalid move. Try again.\n");
    return;
  }

  board[row][col] = currentPlayer;
  numMoves++;
}

// Function to make the AI's move using the minimax algorithm
void makeAIMove() {
  int bestRow = -1;
  int bestCol = -1;
  int bestScore = -10000;

  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == EMPTY) {
        // Make the move
        board[i][j] = currentPlayer;

        // Evaluate the board
        int score = minimax(0, false);

        // Undo the move
        board[i][j] = EMPTY;

        // Update the best move if this move is better
        if (score > bestScore) {
          bestScore = score;
          bestRow = i;
          bestCol = j;
        }
      }
    }
  }

  // Make the best move
  makeMove(bestRow, bestCol);
}

// Function to evaluate the game board using the minimax algorithm
int evaluateBoard() {
  // Check if the game is over
  int winStatus = checkWin();
  if (winStatus == 1) {
    return 10;
  } else if (winStatus == 2) {
    return -10;
  } else {
    return 0;
  }
}

// Function to implement the minimax algorithm
int minimax(int depth, bool maximizingPlayer) {
  // Check if the game is over
  int winStatus = checkWin();
  if (winStatus == 1) {
    return 10;
  } else if (winStatus == 2) {
    return -10;
  } else if (numMoves == BOARD_SIZE * BOARD_SIZE) {
    return 0;
  }

  // Evaluate the board
  int score = evaluateBoard();
  if (score != 0) {
    return score;
  }

  // Get the best move
  int bestScore = maximizingPlayer ? -10000 : 10000;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == EMPTY) {
        // Make the move
        board[i][j] = maximizingPlayer ? currentPlayer : (currentPlayer == PLAYER_X ? PLAYER_O : PLAYER_X);

        // Evaluate the board
        int s = minimax(depth + 1, !maximizingPlayer);

        // Undo the move
        board[i][j] = EMPTY;

        // Update the best move if this move is better
        if ((maximizingPlayer && s > bestScore) || (!maximizingPlayer && s < bestScore)) {
          bestScore = s;
        }
      }
    }
  }

  return bestScore;
}

// Function to swap the current player
void swapPlayers() {
  currentPlayer = currentPlayer == PLAYER_X ? PLAYER_O : PLAYER_X;
}