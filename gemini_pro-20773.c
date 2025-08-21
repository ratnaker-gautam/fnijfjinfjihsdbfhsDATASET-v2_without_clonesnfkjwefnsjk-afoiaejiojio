//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Screen dimensions
#define WIDTH 80
#define HEIGHT 25

// Paddle dimensions
#define PADDLE_WIDTH 4
#define PADDLE_HEIGHT 5

// Ball dimensions
#define BALL_WIDTH 2
#define BALL_HEIGHT 2

// Player and AI paddle positions
int player_paddle_y = HEIGHT / 2;
int ai_paddle_y = HEIGHT / 2;

// Ball position and velocity
int ball_x = WIDTH / 2;
int ball_y = HEIGHT / 2;
int ball_dx = 1;
int ball_dy = 1;

// Scores
int player_score = 0;
int ai_score = 0;

// Game over flag
int game_over = 0;

// Function to initialize the game
void init_game() {
  // Reset the scores
  player_score = 0;
  ai_score = 0;

  // Reset the ball position and velocity
  ball_x = WIDTH / 2;
  ball_y = HEIGHT / 2;
  ball_dx = 1;
  ball_dy = 1;

  // Reset the paddle positions
  player_paddle_y = HEIGHT / 2;
  ai_paddle_y = HEIGHT / 2;
}

// Function to draw the game screen
void draw_screen() {
  // Clear the screen
  system("clear");

  // Draw the top and bottom borders
  for (int i = 0; i < WIDTH; i++) {
    printf("#");
  }
  printf("\n");

  // Draw the left and right borders
  for (int i = 0; i < HEIGHT; i++) {
    printf("#");
    for (int j = 0; j < WIDTH - 2; j++) {
      printf(" ");
    }
    printf("#\n");
  }

  // Draw the paddles
  for (int i = 0; i < PADDLE_HEIGHT; i++) {
    printf("#");
    for (int j = 0; j < PADDLE_WIDTH - 2; j++) {
      printf(" ");
    }
    printf("#\n");
  }

  // Draw the ball
  for (int i = 0; i < BALL_HEIGHT; i++) {
    for (int j = 0; j < BALL_WIDTH; j++) {
      printf("o");
    }
    printf("\n");
  }

  // Draw the scores
  printf("Player: %d\n", player_score);
  printf("AI: %d\n", ai_score);
}

// Function to update the game state
void update_game() {
  // Update the ball position
  ball_x += ball_dx;
  ball_y += ball_dy;

  // Check if the ball has hit the left or right wall
  if (ball_x <= 0 || ball_x >= WIDTH - BALL_WIDTH) {
    ball_dx *= -1;
  }

  // Check if the ball has hit the top or bottom wall
  if (ball_y <= 0 || ball_y >= HEIGHT - BALL_HEIGHT) {
    ball_dy *= -1;
  }

  // Check if the ball has hit the player paddle
  if (ball_x <= PADDLE_WIDTH && ball_y >= player_paddle_y && ball_y <= player_paddle_y + PADDLE_HEIGHT) {
    ball_dx *= -1;
  }

  // Check if the ball has hit the AI paddle
  if (ball_x >= WIDTH - PADDLE_WIDTH - BALL_WIDTH && ball_y >= ai_paddle_y && ball_y <= ai_paddle_y + PADDLE_HEIGHT) {
    ball_dx *= -1;
  }

  // Check if the player has scored a point
  if (ball_x <= 0) {
    player_score++;
    init_game();
  }

  // Check if the AI has scored a point
  if (ball_x >= WIDTH - BALL_WIDTH) {
    ai_score++;
    init_game();
  }

  // Move the AI paddle
  if (ball_y > ai_paddle_y + PADDLE_HEIGHT / 2) {
    ai_paddle_y++;
  } else if (ball_y < ai_paddle_y + PADDLE_HEIGHT / 2) {
    ai_paddle_y--;
  }
}

// Function to handle input
void handle_input() {
  // Get the player's input
  char input = getchar();

  // Move the player paddle up or down
  if (input == 'w') {
    player_paddle_y--;
  } else if (input == 's') {
    player_paddle_y++;
  }
}

// Main game loop
int main() {
  // Initialize the game
  init_game();

  // Draw the game screen
  draw_screen();

  // Main game loop
  while (!game_over) {
    // Handle input
    handle_input();

    // Update the game state
    update_game();

    // Draw the game screen
    draw_screen();
  }

  return 0;
}