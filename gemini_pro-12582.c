//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>

#define BOARD_SIZE 8
#define RED 1
#define BLACK 2
#define EMPTY 0

typedef struct {
  int row;
  int col;
} Position;

typedef struct {
  int player;
  bool isKing;
} Piece;

Piece board[BOARD_SIZE][BOARD_SIZE];

void printBoard() {
  printf("  ");
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%c ", 'a' + i);
  }
  printf("\n");

  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i + 1);
    for (int j = 0; j < BOARD_SIZE; j++) {
      switch (board[i][j].player) {
        case EMPTY:
          printf("  ");
          break;
        case RED:
          printf("R ");
          break;
        case BLACK:
          printf("B ");
          break;
      }
    }
    printf("\n");
  }
}

bool isValidMove(Position start, Position end) {
  int dx = abs(end.col - start.col);
  int dy = abs(end.row - start.row);

  if (dx != dy || dx == 0) {
    return false;
  }

  if (board[start.row][start.col].player == RED) {
    return end.row < start.row;
  } else if (board[start.row][start.col].player == BLACK) {
    return end.row > start.row;
  } else {
    return false;
  }
}

bool isCaptureMove(Position start, Position end) {
  int dx = end.col - start.col;
  int dy = end.row - start.row;

  if (abs(dx) != 2 || abs(dy) != 2) {
    return false;
  }

  int midX = start.col + dx / 2;
  int midY = start.row + dy / 2;

  return board[midY][midX].player != EMPTY;
}

bool canCapture(Position start) {
  Position directions[4] = {{-1, -1}, {-1, 1}, {1, -1}, {1, 1}};

  for (int i = 0; i < 4; i++) {
    Position end = {start.row + directions[i].row, start.col + directions[i].col};

    if (isValidMove(start, end) && isCaptureMove(start, end)) {
      return true;
    }
  }

  return false;
}

bool makeMove(Position start, Position end) {
  if (!isValidMove(start, end)) {
    return false;
  }

  if (isCaptureMove(start, end)) {
    int dx = end.col - start.col;
    int dy = end.row - start.row;

    int midX = start.col + dx / 2;
    int midY = start.row + dy / 2;

    board[midY][midX].player = EMPTY;
  }

  board[end.row][end.col] = board[start.row][start.col];
  board[start.row][start.col].player = EMPTY;

  if (end.row == 0 && board[end.row][end.col].player == RED) {
    board[end.row][end.col].isKing = true;
  } else if (end.row == BOARD_SIZE - 1 && board[end.row][end.col].player == BLACK) {
    board[end.row][end.col].isKing = true;
  }

  return true;
}

bool canMove(Position start) {
  Position directions[4] = {{-1, -1}, {-1, 1}, {1, -1}, {1, 1}};

  for (int i = 0; i < 4; i++) {
    Position end = {start.row + directions[i].row, start.col + directions[i].col};

    if (isValidMove(start, end)) {
      return true;
    }
  }

  return false;
}

int main() {
  // Initialize the board
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if ((i + j) % 2 == 0) {
        if (i < 3) {
          board[i][j].player = RED;
        } else if (i > 4) {
          board[i][j].player = BLACK;
        } else {
          board[i][j].player = EMPTY;
        }
      } else {
        board[i][j].player = EMPTY;
      }
      board[i][j].isKing = false;
    }
  }

  // Print the initial board
  printBoard();

  bool gameOver = false;
  int currentPlayer = RED;

  while (!gameOver) {
    printf("Player %d's turn\n", currentPlayer);

    // Get the player's move
    Position start, end;
    printf("Enter the start position (e.g. a1): ");
    scanf("%c%d", &start.col, &start.row);
    start.col -= 'a';
    start.row--;
    printf("Enter the end position (e.g. b2): ");
    scanf("%c%d", &end.col, &end.row);
    end.col -= 'a';
    end.row--;

    // Check if the move is valid
    if (!makeMove(start, end)) {
      printf("Invalid move. Try again.\n");
      continue;
    }

    // Check if the game is over
    if (!canMove(start) && !canMove(end)) {
      gameOver = true;
      printf("Game over! Player %d wins.\n", currentPlayer);
    }

    // Switch to the next player
    currentPlayer = 3 - currentPlayer;

    // Print the updated board
    printBoard();
  }

  return 0;
}