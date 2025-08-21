//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: immersive
#include <stdio.h>
#include <stdlib.h>

// Board size
#define BOARD_SIZE 8

// Player types
#define PLAYER_ONE 1
#define PLAYER_TWO 2

// Game state
#define GAME_IN_PROGRESS 0
#define PLAYER_ONE_WINS 1
#define PLAYER_TWO_WINS 2

// Piece types
#define EMPTY 0
#define PLAYER_ONE_PIECE 1
#define PLAYER_TWO_PIECE 2
#define PLAYER_ONE_KING 3
#define PLAYER_TWO_KING 4

// Function prototypes
void initializeBoard(int board[][BOARD_SIZE]);
void printBoard(int board[][BOARD_SIZE]);
int makeMove(int board[][BOARD_SIZE], int player, int fromRow, int fromCol, int toRow, int toCol);
int checkGameState(int board[][BOARD_SIZE]);

int main() {
  // Initialize the game board
  int board[BOARD_SIZE][BOARD_SIZE];
  initializeBoard(board);

  // Print the initial game board
  printf("Initial game board:\n");
  printBoard(board);

  // Game loop
  int player = PLAYER_ONE;
  while (1) {
    // Get the player's move
    int fromRow, fromCol, toRow, toCol;
    printf("Player %d, enter your move (from row, from column, to row, to column): ", player);
    scanf("%d %d %d %d", &fromRow, &fromCol, &toRow, &toCol);

    // Make the move
    int moveResult = makeMove(board, player, fromRow, fromCol, toRow, toCol);

    // Check the game state
    int gameState = checkGameState(board);

    // Print the updated game board
    printf("Updated game board:\n");
    printBoard(board);

    // Check if the game is over
    if (gameState == PLAYER_ONE_WINS) {
      printf("Player One wins!\n");
      break;
    } else if (gameState == PLAYER_TWO_WINS) {
      printf("Player Two wins!\n");
      break;
    }

    // Switch to the other player
    player = (player == PLAYER_ONE) ? PLAYER_TWO : PLAYER_ONE;
  }

  return 0;
}

void initializeBoard(int board[][BOARD_SIZE]) {
  // Set all squares to empty
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = EMPTY;
    }
  }

  // Set the starting positions of the pieces
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if ((i + j) % 2 == 0) {
        board[i][j] = PLAYER_ONE_PIECE;
      }
    }
  }

  for (int i = 5; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if ((i + j) % 2 == 0) {
        board[i][j] = PLAYER_TWO_PIECE;
      }
    }
  }
}

void printBoard(int board[][BOARD_SIZE]) {
  printf("  ");
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i);
  }
  printf("\n");

  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i);
    for (int j = 0; j < BOARD_SIZE; j++) {
      switch (board[i][j]) {
        case EMPTY:
          printf("  ");
          break;
        case PLAYER_ONE_PIECE:
          printf("o ");
          break;
        case PLAYER_TWO_PIECE:
          printf("x ");
          break;
        case PLAYER_ONE_KING:
          printf("O ");
          break;
        case PLAYER_TWO_KING:
          printf("X ");
          break;
      }
    }
    printf("\n");
  }
}

int makeMove(int board[][BOARD_SIZE], int player, int fromRow, int fromCol, int toRow, int toCol) {
  // Check if the move is valid
  if (board[fromRow][fromCol] != (player == PLAYER_ONE ? PLAYER_ONE_PIECE : PLAYER_TWO_PIECE)) {
    printf("Invalid move: You can only move your own pieces.\n");
    return -1;
  }

  if (abs(toRow - fromRow) != 1 || abs(toCol - fromCol) != 1) {
    printf("Invalid move: You can only move one square diagonally.\n");
    return -1;
  }

  if (board[toRow][toCol] != EMPTY) {
    printf("Invalid move: The square you are moving to is not empty.\n");
    return -1;
  }

  // Move the piece
  board[toRow][toCol] = board[fromRow][fromCol];
  board[fromRow][fromCol] = EMPTY;

  // Check if the piece has become a king
  if (player == PLAYER_ONE && toRow == 0) {
    board[toRow][toCol] = PLAYER_ONE_KING;
  } else if (player == PLAYER_TWO && toRow == BOARD_SIZE - 1) {
    board[toRow][toCol] = PLAYER_TWO_KING;
  }

  return 0;
}

int checkGameState(int board[][BOARD_SIZE]) {
  // Check if player one has any pieces left
  int playerOnePieces = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == PLAYER_ONE_PIECE || board[i][j] == PLAYER_ONE_KING) {
        playerOnePieces++;
      }
    }
  }

  if (playerOnePieces == 0) {
    return PLAYER_TWO_WINS;
  }

  // Check if player two has any pieces left
  int playerTwoPieces = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == PLAYER_TWO_PIECE || board[i][j] == PLAYER_TWO_KING) {
        playerTwoPieces++;
      }
    }
  }

  if (playerTwoPieces == 0) {
    return PLAYER_ONE_WINS;
  }

  // Check if the game is in progress
  return GAME_IN_PROGRESS;
}