//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8
#define EMPTY 0
#define BLACK 1
#define WHITE 2
#define RED 3
#define GREEN 4
#define BLUE 5
#define YELLOW 6
#define MAGENTA 7
#define CYAN 8

#define UP 1
#define DOWN 2
#define LEFT 3
#define RIGHT 4

typedef struct {
  int color;
  int direction;
} piece;

piece board[BOARD_SIZE][BOARD_SIZE];

void print_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      switch (board[i][j].color) {
        case EMPTY:
          printf("  ");
          break;
        case BLACK:
          printf("██");
          break;
        case WHITE:
          printf("▓▓");
          break;
        case RED:
          printf("■");
          break;
        case GREEN:
          printf("●");
          break;
        case BLUE:
          printf("■");
          break;
        case YELLOW:
          printf("●");
          break;
        case MAGENTA:
          printf("▒");
          break;
        case CYAN:
          printf("▒");
          break;
      }
    }
    printf("\n");
  }
}

int main() {
  // Initialize the board
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j].color = EMPTY;
      board[i][j].direction = UP;
    }
  }

  // Place the pieces on the board
  for (int i = 0; i < BOARD_SIZE; i++) {
    board[i][0].color = BLACK;
    board[i][BOARD_SIZE - 1].color = WHITE;
  }

  // Print the board
  print_board();

  return 0;
}