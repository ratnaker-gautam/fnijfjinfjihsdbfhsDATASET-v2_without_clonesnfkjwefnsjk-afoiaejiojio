//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: Ada Lovelace
// Ada Lovelace-Style Pong Game with AI Opponent

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Initialize the game board
char board[20][60];
int player_x = 5;
int player_y = 10;
int ai_x = 54;
int ai_y = 10;
int ball_x = 20;
int ball_y = 10;
int ball_dx = 1;
int ball_dy = 1;
int score = 0;

// Function to draw the game board
void draw_board() {
  // Clear the screen
  for (int i = 0; i < 20; i++) {
    for (int j = 0; j < 60; j++) {
      board[i][j] = ' ';
    }
  }

  // Draw the player
  for (int i = 0; i < 3; i++) {
    board[player_y + i][player_x] = '|';
  }

  // Draw the AI
  for (int i = 0; i < 3; i++) {
    board[ai_y + i][ai_x] = '|';
  }

  // Draw the ball
  board[ball_y][ball_x] = 'O';

  // Print the game board
  for (int i = 0; i < 20; i++) {
    for (int j = 0; j < 60; j++) {
      printf("%c", board[i][j]);
    }
    printf("\n");
  }
}

// Function to move the player
void move_player(int dy) {
  // Check if the player is within the bounds of the board
  if (player_y + dy < 0 || player_y + dy > 19) {
    return;
  }

  // Move the player
  player_y += dy;
}

// Function to move the AI
void move_ai() {
  // Check if the AI is within the bounds of the board
  if (ai_y < 0 || ai_y > 19) {
    return;
  }

  // Move the AI towards the ball
  if (ball_y > ai_y) {
    ai_y++;
  } else if (ball_y < ai_y) {
    ai_y--;
  }
}

// Function to update the position of the ball
void update_ball() {
  // Check if the ball has hit the player or AI
  if (ball_x == player_x && ball_y >= player_y && ball_y <= player_y + 2) {
    ball_dx = -ball_dx;
    score++;
  } else if (ball_x == ai_x && ball_y >= ai_y && ball_y <= ai_y + 2) {
    ball_dx = -ball_dx;
  }

  // Check if the ball has hit the left or right wall
  if (ball_x <= 0 || ball_x >= 59) {
    ball_dx = -ball_dx;
  }

  // Check if the ball has hit the top or bottom wall
  if (ball_y <= 0 || ball_y >= 19) {
    ball_dy = -ball_dy;
  }

  // Move the ball
  ball_x += ball_dx;
  ball_y += ball_dy;
}

// Main game loop
int main() {
  // Initialize the random seed
  srand(time(NULL));

  // Draw the initial game board
  draw_board();

  // Game loop
  while (1) {
    // Get input from the player
    int key = getchar();

    // Move the player or AI
    if (key == 'w') {
      move_player(-1);
    } else if (key == 's') {
      move_player(1);
    }
    move_ai();

    // Update the position of the ball
    update_ball();

    // Draw the game board
    draw_board();

    // Check if the game is over
    if (ball_x == 0 || ball_x == 59) {
      break;
    }
  }

  // Display the game over message
  printf("Game over! Your score is %d\n", score);

  return 0;
}