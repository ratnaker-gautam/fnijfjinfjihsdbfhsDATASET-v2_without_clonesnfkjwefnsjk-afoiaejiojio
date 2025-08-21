//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

// Constants
#define BOARD_SIZE 8
#define EMPTY 0
#define BLACK 1
#define WHITE -1

// Function prototypes
void printBoard(int board[BOARD_SIZE][BOARD_SIZE]);
int makeMove(int board[BOARD_SIZE][BOARD_SIZE], int player, int x1, int y1, int x2, int y2);
int checkWinner(int board[BOARD_SIZE][BOARD_SIZE]);

// Main function
int main() {
  // Initialize the game board
  int board[BOARD_SIZE][BOARD_SIZE] = {
    {EMPTY, BLACK, EMPTY, BLACK, EMPTY, BLACK, EMPTY, BLACK},
    {BLACK, EMPTY, BLACK, EMPTY, BLACK, EMPTY, BLACK, EMPTY},
    {EMPTY, BLACK, EMPTY, BLACK, EMPTY, BLACK, EMPTY, BLACK},
    {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
    {WHITE, EMPTY, WHITE, EMPTY, WHITE, EMPTY, WHITE, EMPTY},
    {EMPTY, WHITE, EMPTY, WHITE, EMPTY, WHITE, EMPTY, WHITE},
    {WHITE, EMPTY, WHITE, EMPTY, WHITE, EMPTY, WHITE, EMPTY}
  };

  // Print the initial game board
  printBoard(board);

  // Get the players' moves
  int player = BLACK;
  while (1) {
    int x1, y1, x2, y2;
    printf("Player %d, enter your move (x1, y1, x2, y2): ", player);
    scanf("%d %d %d %d", &x1, &y1, &x2, &y2);

    // Make the move
    int result = makeMove(board, player, x1, y1, x2, y2);

    // Check if the move was valid
    if (result == 0) {
      printf("Invalid move. Try again.\n");
    } else {
      // Print the game board
      printBoard(board);

      // Check if the game is over
      int winner = checkWinner(board);
      if (winner != EMPTY) {
        printf("Player %d wins!\n", winner);
        break;
      }

      // Switch players
      player = -player;
    }
  }

  return 0;
}

// Function to print the game board
void printBoard(int board[BOARD_SIZE][BOARD_SIZE]) {
  printf("   ");
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i);
  }
  printf("\n");

  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i);
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == EMPTY) {
        printf("  ");
      } else if (board[i][j] == BLACK) {
        printf("B ");
      } else if (board[i][j] == WHITE) {
        printf("W ");
      }
    }
    printf("\n");
  }
}

// Function to make a move
int makeMove(int board[BOARD_SIZE][BOARD_SIZE], int player, int x1, int y1, int x2, int y2) {
  // Check if the move is valid
  if (x1 < 0 || x1 >= BOARD_SIZE || y1 < 0 || y1 >= BOARD_SIZE ||
      x2 < 0 || x2 >= BOARD_SIZE || y2 < 0 || y2 >= BOARD_SIZE ||
      board[x1][y1] != player ||
      board[x2][y2] != EMPTY) {
    return 0;
  }

  // Move the piece
  board[x1][y1] = EMPTY;
  board[x2][y2] = player;

  return 1;
}

// Function to check if the game is over
int checkWinner(int board[BOARD_SIZE][BOARD_SIZE]) {
  // Check if there are any empty squares left
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == EMPTY) {
        return EMPTY;
      }
    }
  }

  // Check if either player has won
  int blackCount = 0;
  int whiteCount = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == BLACK) {
        blackCount++;
      } else if (board[i][j] == WHITE) {
        whiteCount++;
      }
    }
  }

  if (blackCount == 0) {
    return WHITE;
  } else if (whiteCount == 0) {
    return BLACK;
  } else {
    return EMPTY;
  }
}