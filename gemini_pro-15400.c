//GEMINI-pro DATASET v1.0 Category: Breakout Game Clone ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Declare the game board
char board[20][40];

// Declare the ball and paddle positions
int ball_x, ball_y, paddle_x;

// Declare the ball and paddle velocities
int ball_vx, ball_vy, paddle_vx;

// Declare the score
int score;

// Declare the game over flag
int game_over;

// Initialize the game board
void init_board() {
  for (int i = 0; i < 20; i++) {
    for (int j = 0; j < 40; j++) {
      board[i][j] = ' ';
    }
  }
}

// Draw the game board
void draw_board() {
  for (int i = 0; i < 20; i++) {
    for (int j = 0; j < 40; j++) {
      printf("%c", board[i][j]);
    }
    printf("\n");
  }
}

// Initialize the ball and paddle
void init_ball_paddle() {
  ball_x = 10;
  ball_y = 10;
  ball_vx = 1;
  ball_vy = 1;
  paddle_x = 10;
  paddle_vx = 0;
}

// Move the ball and paddle
void move_ball_paddle() {
  // Move the ball
  ball_x += ball_vx;
  ball_y += ball_vy;

  // Check if the ball has hit the top of the board
  if (ball_y <= 0) {
    ball_vy = -ball_vy;
  }

  // Check if the ball has hit the bottom of the board
  if (ball_y >= 19) {
    game_over = 1;
  }

  // Check if the ball has hit the left side of the board
  if (ball_x <= 0) {
    ball_vx = -ball_vx;
  }

  // Check if the ball has hit the right side of the board
  if (ball_x >= 39) {
    ball_vx = -ball_vx;
  }

  // Check if the ball has hit the paddle
  if (ball_x == paddle_x && ball_y == 19) {
    ball_vy = -ball_vy;
  }

  // Move the paddle
  paddle_x += paddle_vx;

  // Check if the paddle has reached the left side of the board
  if (paddle_x <= 0) {
    paddle_x = 0;
  }

  // Check if the paddle has reached the right side of the board
  if (paddle_x >= 39) {
    paddle_x = 39;
  }
}

// Handle keyboard input
void handle_input() {
  // Get the current keypress
  int keypress = getchar();

  // Check if the keypress is left or right
  if (keypress == 'a') {
    paddle_vx = -1;
  } else if (keypress == 'd') {
    paddle_vx = 1;
  } else {
    paddle_vx = 0;
  }
}

// Update the game
void update() {
  // Move the ball and paddle
  move_ball_paddle();

  // Handle keyboard input
  handle_input();

  // Check if the ball has hit a block
  for (int i = 0; i < 20; i++) {
    for (int j = 0; j < 40; j++) {
      if (board[i][j] == '#' && ball_x == j && ball_y == i) {
        board[i][j] = ' ';
        score++;
      }
    }
  }

  // Check if the game is over
  if (game_over) {
    printf("Game over! Score: %d\n", score);
    exit(0);
  }
}

// Main game loop
int main() {
  // Initialize the game board
  init_board();

  // Initialize the ball and paddle
  init_ball_paddle();

  // Main game loop
  while (!game_over) {
    // Update the game
    update();

    // Draw the game board
    draw_board();
  }

  return 0;
}