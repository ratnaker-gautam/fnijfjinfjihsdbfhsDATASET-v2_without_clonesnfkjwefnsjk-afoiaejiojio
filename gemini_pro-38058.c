//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Board size
#define SIZE 8

// Player types
#define RED 1
#define BLACK 2

// Game state
#define PLAYING 1
#define RED_WIN 2
#define BLACK_WIN 3

// Function prototypes
void printBoard(int board[SIZE][SIZE]);
int checkMove(int board[SIZE][SIZE], int player, int fromRow, int fromCol, int toRow, int toCol);
void makeMove(int board[SIZE][SIZE], int player, int fromRow, int fromCol, int toRow, int toCol);
int checkWinner(int board[SIZE][SIZE]);

// Main function
int main() {
  // Initialize the board
  int board[SIZE][SIZE];
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      if ((i + j) % 2 == 0) {
        board[i][j] = 0;  // Empty square
      } else if (i < 3) {
        board[i][j] = BLACK;  // Black piece
      } else if (i > 4) {
        board[i][j] = RED;  // Red piece
      }
    }
  }

  // Print the board
  printBoard(board);

  // Game loop
  int player = RED;
  int gameState = PLAYING;
  while (gameState == PLAYING) {
    // Get the player's move
    int fromRow, fromCol, toRow, toCol;
    printf("Player %d, enter your move (from row, from column, to row, to column): ", player);
    scanf("%d %d %d %d", &fromRow, &fromCol, &toRow, &toCol);

    // Check if the move is valid
    int validMove = checkMove(board, player, fromRow, fromCol, toRow, toCol);
    if (!validMove) {
      printf("Invalid move. Try again.\n");
      continue;
    }

    // Make the move
    makeMove(board, player, fromRow, fromCol, toRow, toCol);

    // Print the board
    printBoard(board);

    // Check if there is a winner
    gameState = checkWinner(board);
  }

  // Print the game state
  if (gameState == RED_WIN) {
    printf("Red wins!");
  } else if (gameState == BLACK_WIN) {
    printf("Black wins!");
  } else {
    printf("Draw!");
  }

  return 0;
}

// Function to print the board
void printBoard(int board[SIZE][SIZE]) {
  printf("  ");
  for (int i = 0; i < SIZE; i++) {
    printf("%d ", i);
  }
  printf("\n");

  for (int i = 0; i < SIZE; i++) {
    printf("%d ", i);
    for (int j = 0; j < SIZE; j++) {
      if (board[i][j] == 0) {
        printf("  ");
      } else if (board[i][j] == RED) {
        printf("R ");
      } else if (board[i][j] == BLACK) {
        printf("B ");
      }
    }
    printf("\n");
  }
}

// Function to check if a move is valid
int checkMove(int board[SIZE][SIZE], int player, int fromRow, int fromCol, int toRow, int toCol) {
  // Check if the from and to squares are valid
  if (fromRow < 0 || fromRow >= SIZE || fromCol < 0 || fromCol >= SIZE || toRow < 0 || toRow >= SIZE || toCol < 0 || toCol >= SIZE) {
    return 0;
  }

  // Check if the from square contains a piece of the current player
  if (board[fromRow][fromCol] != player) {
    return 0;
  }

  // Check if the to square is empty
  if (board[toRow][toCol] != 0) {
    return 0;
  }

  // Check if the move is a diagonal move
  if (abs(fromRow - toRow) != abs(fromCol - toCol)) {
    return 0;
  }

  // Check if the move is a single move
  if (abs(fromRow - toRow) == 1 && abs(fromCol - toCol) == 1) {
    return 1;
  }

  // Check if the move is a jump move
  if (abs(fromRow - toRow) == 2 && abs(fromCol - toCol) == 2) {
    // Check if there is an opponent's piece in the square between the from and to squares
    int midRow = (fromRow + toRow) / 2;
    int midCol = (fromCol + toCol) / 2;
    if (board[midRow][midCol] != -player) {
      return 0;
    }

    return 1;
  }

  // The move is not valid
  return 0;
}

// Function to make a move
void makeMove(int board[SIZE][SIZE], int player, int fromRow, int fromCol, int toRow, int toCol) {
  // Move the piece
  board[toRow][toCol] = board[fromRow][fromCol];
  board[fromRow][fromCol] = 0;

  // Check if the piece has become a king
  if (player == RED && toRow == 0) {
    board[toRow][toCol] = RED | 1;
  } else if (player == BLACK && toRow == 7) {
    board[toRow][toCol] = BLACK | 1;
  }

  // Check if the opponent's piece has been captured
  if (abs(fromRow - toRow) == 2 && abs(fromCol - toCol) == 2) {
    int midRow = (fromRow + toRow) / 2;
    int midCol = (fromCol + toCol) / 2;
    board[midRow][midCol] = 0;
  }
}

// Function to check if there is a winner
int checkWinner(int board[SIZE][SIZE]) {
  // Check if all of the player's pieces have been captured
  int redCount = 0;
  int blackCount = 0;
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      if (board[i][j] == RED) {
        redCount++;
      } else if (board[i][j] == BLACK) {
        blackCount++;
      }
    }
  }

  if (redCount == 0) {
    return BLACK_WIN;
  } else if (blackCount == 0) {
    return RED_WIN;
  }

  // Check if there are no valid moves for the current player
  int player = RED;
  while (player <= BLACK) {
    int validMove = 0;
    for (int i = 0; i < SIZE; i++) {
      for (int j = 0; j < SIZE; j++) {
        if (board[i][j] == player) {
          for (int k = 0; k < SIZE; k++) {
            for (int l = 0; l < SIZE; l++) {
              if (checkMove(board, player, i, j, k, l)) {
                validMove = 1;
                break;
              }
            }
          }
        }
      }
    }

    if (!validMove) {
      if (player == RED) {
        return BLACK_WIN;
      } else {
        return RED_WIN;
      }
    }

    player = -player;
  }

  // The game is a draw
  return PLAYING;
}