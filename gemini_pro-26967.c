//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
  int x, y;
} point;

typedef struct {
  point p;
  int color;
} piece;

typedef struct {
  piece board[8][8];
} board;

int main() {
  srand(time(NULL));

  board b;
  for (int i = 0; i < 8; i++) {
    for (int j = 0; j < 8; j++) {
      b.board[i][j].p.x = i;
      b.board[i][j].p.y = j;
      if ((i + j) % 2 == 0) {
        if (i < 3) {
          b.board[i][j].color = -1;
        } else if (i > 4) {
          b.board[i][j].color = 1;
        } else {
          b.board[i][j].color = 0;
        }
      } else {
        b.board[i][j].color = 0;
      }
    }
  }

  while (1) {
    // Print the board
    printf("\n  ");
    for (int i = 0; i < 8; i++) {
      printf("%d ", i + 1);
    }
    printf("\n");
    for (int i = 0; i < 8; i++) {
      printf("%d ", i + 1);
      for (int j = 0; j < 8; j++) {
        if (b.board[i][j].color == 0) {
          printf("  ");
        } else if (b.board[i][j].color == -1) {
          printf("B ");
        } else {
          printf("W ");
        }
      }
      printf("\n");
    }

    // Get the player's move
    int from_x, from_y, to_x, to_y;
    printf("Enter the coordinates of the piece you want to move (from x,y to x,y): ");
    scanf("%d %d %d %d", &from_x, &from_y, &to_x, &to_y);

    // Check if the move is valid
    if (from_x < 1 || from_x > 8 || from_y < 1 || from_y > 8 || to_x < 1 || to_x > 8 || to_y < 1 || to_y > 8) {
      printf("Invalid move. Please try again.\n");
      continue;
    }
    if (b.board[from_x - 1][from_y - 1].color == 0) {
      printf("There is no piece at that location. Please try again.\n");
      continue;
    }
    if (b.board[from_x - 1][from_y - 1].color == b.board[to_x - 1][to_y - 1].color) {
      printf("You cannot move a piece to a location that is already occupied by a piece of the same color. Please try again.\n");
      continue;
    }
    if (abs(to_x - from_x) != abs(to_y - from_y)) {
      printf("Invalid move. Pieces can only move diagonally. Please try again.\n");
      continue;
    }
    if (abs(to_x - from_x) == 1) {
      if (b.board[from_x - 1][from_y - 1].color == -1) {
        if (to_x < from_x) {
          printf("Invalid move. Black pieces can only move forward. Please try again.\n");
          continue;
        }
      } else {
        if (to_x > from_x) {
          printf("Invalid move. White pieces can only move forward. Please try again.\n");
          continue;
        }
      }
    } else if (abs(to_x - from_x) == 2) {
      if (b.board[(from_x + to_x) / 2 - 1][(from_y + to_y) / 2 - 1].color == 0) {
        printf("Invalid move. You can only jump over an opponent's piece if there is a piece of your own color behind it. Please try again.\n");
        continue;
      }
      if (b.board[(from_x + to_x) / 2 - 1][(from_y + to_y) / 2 - 1].color == b.board[from_x - 1][from_y - 1].color) {
        printf("Invalid move. You cannot jump over a piece of your own color. Please try again.\n");
        continue;
      }
      b.board[(from_x + to_x) / 2 - 1][(from_y + to_y) / 2 - 1].color = 0;
    } else {
      printf("Invalid move. Pieces can only move one or two spaces at a time. Please try again.\n");
      continue;
    }

    // Apply the move
    b.board[to_x - 1][to_y - 1].color = b.board[from_x - 1][from_y - 1].color;
    b.board[from_x - 1][from_y - 1].color = 0;

    // Check if the game is over
    int black_count = 0, white_count = 0;
    for (int i = 0; i < 8; i++) {
      for (int j = 0; j < 8; j++) {
        if (b.board[i][j].color == -1) {
          black_count++;
        } else if (b.board[i][j].color == 1) {
          white_count++;
        }
      }
    }
    if (black_count == 0) {
      printf("White wins!\n");
      break;
    } else if (white_count == 0) {
      printf("Black wins!\n");
      break;
    }
  }

  return 0;
}