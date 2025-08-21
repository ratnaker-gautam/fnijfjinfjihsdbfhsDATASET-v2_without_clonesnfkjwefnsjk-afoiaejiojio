//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 5
#define BALL_SIZE 2

int board[BOARD_SIZE][BOARD_SIZE];
int ball_x, ball_y;

void draw_board() {
  for (int r = 0; r < BOARD_SIZE; r++) {
    for (int c = 0; c < BOARD_SIZE; c++) {
      printf("%c ", board[r][c] ? '#' : '.');
    }
    printf("\n");
  }
}

void move_ball(int dx, int dy) {
  ball_x += dx;
  ball_y += dy;

  if (ball_x < 0 || ball_x >= BOARD_SIZE) {
    ball_x = -dx;
  }

  if (ball_y < 0 || ball_y >= BOARD_SIZE) {
    ball_y = -dy;
  }

  board[ball_x][ball_y] = 1;
}

int main() {
  // Initialize the board
  for (int r = 0; r < BOARD_SIZE; r++) {
    for (int c = 0; c < BOARD_SIZE; c++) {
      board[r][c] = 0;
    }
  }

  // Position the ball
  ball_x = BOARD_SIZE / 2;
  ball_y = BOARD_SIZE - 1;

  // Draw the board
  draw_board();

  // Game loop
  int game_over = 0;
  while (!game_over) {
    // Get the direction of the ball
    int dx = 1;
    int dy = -1;

    // Move the ball
    move_ball(dx, dy);

    // Draw the board
    draw_board();

    // Check if the ball has reached the border
    if (board[ball_x][ball_y] == 1) {
      game_over = 1;
    }
  }

  // Game over message
  printf("Game over!");

  return 0;
}