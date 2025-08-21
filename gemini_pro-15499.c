//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Board dimensions
#define WIDTH 8
#define HEIGHT 8

// Player types
#define BLACK 1
#define WHITE 2

// Piece types
#define EMPTY 0
#define BLACK_PIECE 1
#define BLACK_KING 2
#define WHITE_PIECE 3
#define WHITE_KING 4

// Game state
#define IN_PROGRESS 1
#define BLACK_WON 2
#define WHITE_WON 3
#define DRAW 4

// Function prototypes
void printBoard(int board[HEIGHT][WIDTH]);
int makeMove(int board[HEIGHT][WIDTH], int player, int fromRow, int fromCol, int toRow, int toCol);
int checkGameState(int board[HEIGHT][WIDTH]);

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Create the game board
  int board[HEIGHT][WIDTH];
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if ((i + j) % 2 == 0) {
        board[i][j] = EMPTY;
      } else if (i < 3) {
        board[i][j] = BLACK_PIECE;
      } else if (i > 4) {
        board[i][j] = WHITE_PIECE;
      } else {
        board[i][j] = EMPTY;
      }
    }
  }

  // Print the initial board
  printBoard(board);

  // Set the current player to black
  int currentPlayer = BLACK;

  // Game loop
  while (checkGameState(board) == IN_PROGRESS) {
    // Get the player's move
    int fromRow, fromCol, toRow, toCol;
    printf("Player %d, enter your move (from row, from col, to row, to col): ", currentPlayer);
    scanf("%d %d %d %d", &fromRow, &fromCol, &toRow, &toCol);

    // Make the move
    if (makeMove(board, currentPlayer, fromRow, fromCol, toRow, toCol) == 0) {
      printf("Invalid move. Please try again.\n");
    } else {
      // Switch to the other player
      currentPlayer = currentPlayer == BLACK ? WHITE : BLACK;

      // Print the updated board
      printBoard(board);
    }
  }

  // Check the game state and print the result
  int gameState = checkGameState(board);
  if (gameState == BLACK_WON) {
    printf("Black wins!\n");
  } else if (gameState == WHITE_WON) {
    printf("White wins!\n");
  } else if (gameState == DRAW) {
    printf("Draw!\n");
  }

  return 0;
}

// Prints the game board to the console
void printBoard(int board[HEIGHT][WIDTH]) {
  printf("  ");
  for (int i = 0; i < WIDTH; i++) {
    printf("%d ", i);
  }
  printf("\n");

  for (int i = 0; i < HEIGHT; i++) {
    printf("%d ", i);
    for (int j = 0; j < WIDTH; j++) {
      switch (board[i][j]) {
        case EMPTY:
          printf("  ");
          break;
        case BLACK_PIECE:
          printf("BP");
          break;
        case BLACK_KING:
          printf("BK");
          break;
        case WHITE_PIECE:
          printf("WP");
          break;
        case WHITE_KING:
          printf("WK");
          break;
      }
    }
    printf("\n");
  }
}

// Makes a move on the game board
int makeMove(int board[HEIGHT][WIDTH], int player, int fromRow, int fromCol, int toRow, int toCol) {
  // Check if the move is valid
  if (board[fromRow][fromCol] != (player == BLACK ? BLACK_PIECE : WHITE_PIECE) &&
      board[fromRow][fromCol] != (player == BLACK ? BLACK_KING : WHITE_KING)) {
    return 0;
  }

  if ((abs(toRow - fromRow) == 1 && abs(toCol - fromCol) == 1) ||
      (abs(toRow - fromRow) == 2 && abs(toCol - fromCol) == 2)) {
    // Regular move
    if (board[toRow][toCol] != EMPTY) {
      return 0;
    }
  } else {
    // Jump move
    if (board[toRow][toCol] != EMPTY || board[(fromRow + toRow) / 2][(fromCol + toCol) / 2] !=
                                               (player == BLACK ? WHITE_PIECE : WHITE_KING)) {
      return 0;
    }
  }

  // Make the move
  board[toRow][toCol] = board[fromRow][fromCol];
  board[fromRow][fromCol] = EMPTY;

  // Check if the piece has become a king
  if (player == BLACK && toRow == 0) {
    board[toRow][toCol] = BLACK_KING;
  } else if (player == WHITE && toRow == HEIGHT - 1) {
    board[toRow][toCol] = WHITE_KING;
  }

  return 1;
}

// Checks the game state and returns the winner or a draw
int checkGameState(int board[HEIGHT][WIDTH]) {
  // Check if there are any more black pieces or kings
  int blackCount = 0;
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (board[i][j] == BLACK_PIECE || board[i][j] == BLACK_KING) {
        blackCount++;
      }
    }
  }
  if (blackCount == 0) {
    return WHITE_WON;
  }

  // Check if there are any more white pieces or kings
  int whiteCount = 0;
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (board[i][j] == WHITE_PIECE || board[i][j] == WHITE_KING) {
        whiteCount++;
      }
    }
  }
  if (whiteCount == 0) {
    return BLACK_WON;
  }

  // Check if there are no more moves available for either player
  int blackMoves = 0;
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (board[i][j] == BLACK_PIECE || board[i][j] == BLACK_KING) {
        // Check if there are any valid moves for this piece
        for (int k = 0; k < HEIGHT; k++) {
          for (int l = 0; l < WIDTH; l++) {
            if (makeMove(board, BLACK, i, j, k, l)) {
              blackMoves++;
              break;
            }
          }
        }
      }
    }
  }

  int whiteMoves = 0;
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (board[i][j] == WHITE_PIECE || board[i][j] == WHITE_KING) {
        // Check if there are any valid moves for this piece
        for (int k = 0; k < HEIGHT; k++) {
          for (int l = 0; l < WIDTH; l++) {
            if (makeMove(board, WHITE, i, j, k, l)) {
              whiteMoves++;
              break;
            }
          }
        }
      }
    }
  }

  if (blackMoves == 0 && whiteMoves == 0) {
    return DRAW;
  }

  // No winner yet, so the game is still in progress
  return IN_PROGRESS;
}