//GEMINI-pro DATASET v1.0 Category: Breakout Game Clone ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the playing field
#define WIDTH 80
#define HEIGHT 25

// Define the player's paddle
#define PADDLE_WIDTH 10

// Define the ball
#define BALL_RADIUS 1

// Define the bricks
#define BRICKS_PER_ROW 10
#define BRICKS_PER_COLUMN 5

// Define the game states
#define STATE_PLAYING 0
#define STATE_GAME_OVER 1
#define STATE_VICTORY 2

// Define the player's input
#define KEY_LEFT 'a'
#define KEY_RIGHT 'd'
#define KEY_QUIT 'q'

// Declare the game variables
int state;
int score;
int lives;
int paddle_x;
int ball_x;
int ball_y;
int ball_dx;
int ball_dy;
int bricks[BRICKS_PER_ROW][BRICKS_PER_COLUMN];

// Initialize the game
void init() {
  state = STATE_PLAYING;
  score = 0;
  lives = 3;
  paddle_x = WIDTH / 2;
  ball_x = WIDTH / 2;
  ball_y = HEIGHT - 2;
  ball_dx = 1;
  ball_dy = -1;
  for (int i = 0; i < BRICKS_PER_ROW; i++) {
    for (int j = 0; j < BRICKS_PER_COLUMN; j++) {
      bricks[i][j] = 1;
    }
  }
}

// Draw the game
void draw() {
  // Clear the screen
  printf("\033[2J");

  // Draw the playing field
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
        printf("#");
      } else if (i == ball_y && j == ball_x) {
        printf("O");
      } else if (i == HEIGHT - 1 && j >= paddle_x && j < paddle_x + PADDLE_WIDTH) {
        printf("=");
      } else if (bricks[i / 2][j / 4] == 1) {
        printf("[]");
      } else {
        printf("  ");
      }
    }
    printf("\n");
  }

  // Draw the score and lives
  printf("Score: %d\n", score);
  printf("Lives: %d\n", lives);
}

// Update the game
void update() {
  // Update the ball's position
  ball_x += ball_dx;
  ball_y += ball_dy;

  // Check for collision with the left or right wall
  if (ball_x <= 0 || ball_x >= WIDTH - 1) {
    ball_dx *= -1;
  }

  // Check for collision with the top wall
  if (ball_y <= 0) {
    ball_dy *= -1;
  }

  // Check for collision with the bottom wall
  if (ball_y >= HEIGHT - 1) {
    lives--;
    if (lives == 0) {
      state = STATE_GAME_OVER;
    } else {
      ball_x = WIDTH / 2;
      ball_y = HEIGHT - 2;
      ball_dx = 1;
      ball_dy = -1;
    }
  }

  // Check for collision with the paddle
  if (ball_y == HEIGHT - 2 && ball_x >= paddle_x && ball_x < paddle_x + PADDLE_WIDTH) {
    ball_dy *= -1;
  }

  // Check for collision with a brick
  for (int i = 0; i < BRICKS_PER_ROW; i++) {
    for (int j = 0; j < BRICKS_PER_COLUMN; j++) {
      if (bricks[i][j] == 1 && ball_x >= j * 8 && ball_x < j * 8 + 8 && ball_y >= i * 2 && ball_y < i * 2 + 2) {
        bricks[i][j] = 0;
        score++;
        if (score == BRICKS_PER_ROW * BRICKS_PER_COLUMN) {
          state = STATE_VICTORY;
        }
        ball_dy *= -1;
      }
    }
  }
}

// Handle player input
void handle_input() {
  char input = getchar();
  switch (input) {
    case KEY_LEFT:
      paddle_x--;
      break;
    case KEY_RIGHT:
      paddle_x++;
      break;
    case KEY_QUIT:
      state = STATE_GAME_OVER;
      break;
  }
}

// Main game loop
int main() {
  // Initialize the game
  init();

  // Main game loop
  while (state == STATE_PLAYING) {
    // Draw the game
    draw();

    // Update the game
    update();

    // Handle player input
    handle_input();
  }

  // Game over
  if (state == STATE_GAME_OVER) {
    printf("Game over!\n");
  } else if (state == STATE_VICTORY) {
    printf("Victory!\n");
  }

  return 0;
}