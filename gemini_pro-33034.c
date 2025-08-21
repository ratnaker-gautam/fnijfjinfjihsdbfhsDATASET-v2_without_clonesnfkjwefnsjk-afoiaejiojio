//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Screen dimensions
#define WIDTH 80
#define HEIGHT 25

// Ball and paddle dimensions
#define BALL_SIZE 2
#define PADDLE_WIDTH 5
#define PADDLE_HEIGHT 1

// Player and AI paddle positions
int player_paddle_x = WIDTH / 2;
int ai_paddle_x = WIDTH / 2;

// Ball position and velocity
int ball_x = WIDTH / 2;
int ball_y = HEIGHT / 2;
int ball_vel_x = -1;
int ball_vel_y = 1;

// Game state
int player_score = 0;
int ai_score = 0;
int game_over = 0;

// Function to draw the screen
void draw_screen() {
  // Clear the screen
  printf("\033[2J");

  // Draw the top and bottom walls
  for (int i = 0; i < WIDTH; i++) {
    printf("#");
  }
  printf("\n");
  for (int i = 0; i < WIDTH; i++) {
    printf("#");
  }
  printf("\n");

  // Draw the paddles
  for (int i = 0; i < PADDLE_HEIGHT; i++) {
    printf("%*s", player_paddle_x, "#");
  }
  printf("\n");
  for (int i = 0; i < PADDLE_HEIGHT; i++) {
    printf("%*s", ai_paddle_x, "#");
  }
  printf("\n");

  // Draw the ball
  for (int i = 0; i < BALL_SIZE; i++) {
    for (int j = 0; j < BALL_SIZE; j++) {
      printf("%c", ball_x + i == player_paddle_x && ball_y + j < PADDLE_HEIGHT ? ' ' : '#');
    }
    printf("\n");
  }

  // Display the scores
  printf("Player: %d\nAI: %d\n", player_score, ai_score);
}

// Function to update the game state
void update_game() {
  // Update the ball position
  ball_x += ball_vel_x;
  ball_y += ball_vel_y;

  // Check if the ball has hit the left or right wall
  if (ball_x < 0 || ball_x >= WIDTH) {
    ball_vel_x = -ball_vel_x;
  }

  // Check if the ball has hit the top or bottom wall
  if (ball_y < 0 || ball_y >= HEIGHT) {
    ball_vel_y = -ball_vel_y;
  }

  // Check if the ball has hit the player's paddle
  if (ball_x == player_paddle_x && ball_y >= HEIGHT - PADDLE_HEIGHT) {
    ball_vel_y = -ball_vel_y;
    player_score++;
  }

  // Check if the ball has hit the AI's paddle
  if (ball_x == ai_paddle_x && ball_y < PADDLE_HEIGHT) {
    ball_vel_y = -ball_vel_y;
    ai_score++;
  }

  // Update the AI's paddle position
  if (ball_x > WIDTH / 2) {
    if (ai_paddle_x < ball_x) {
      ai_paddle_x++;
    } else if (ai_paddle_x > ball_x) {
      ai_paddle_x--;
    }
  }
}

// Function to handle player input
void handle_input() {
  // Get the player's input
  char input = getchar();

  // Move the player's paddle left or right
  if (input == 'a' && player_paddle_x > 0) {
    player_paddle_x--;
  } else if (input == 'd' && player_paddle_x < WIDTH - PADDLE_WIDTH) {
    player_paddle_x++;
  }

  // Quit the game
  if (input == 'q') {
    game_over = 1;
  }
}

// Main game loop
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Main game loop
  while (!game_over) {
    // Draw the screen
    draw_screen();

    // Update the game state
    update_game();

    // Check if the player or AI has won
    if (player_score >= 10) {
      printf("Player wins!\n");
      game_over = 1;
    } else if (ai_score >= 10) {
      printf("AI wins!\n");
      game_over = 1;
    }

    // Handle player input
    handle_input();
  }

  return 0;
}