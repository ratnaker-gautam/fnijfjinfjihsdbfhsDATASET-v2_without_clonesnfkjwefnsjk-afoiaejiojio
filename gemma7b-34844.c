//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 5
#define BALL_SIZE 2
#define PADDLE_SIZE 10

// Global variables
int ball_x, ball_y, paddle_x, paddle_y, paddle_speed, direction;

void initialize() {
  // Initialize random seed
  srand(time(NULL));

  // Initialize ball position
  ball_x = rand() % GRID_SIZE;
  ball_y = rand() % GRID_SIZE;

  // Initialize paddle position
  paddle_x = GRID_SIZE / 2;
  paddle_y = GRID_SIZE - PADDLE_SIZE;

  // Initialize paddle speed
  paddle_speed = 0;

  // Initialize direction
  direction = rand() % 2;
}

void update() {
  // Move the ball
  ball_x += direction * paddle_speed;

  // Check if the ball has reached the edge of the grid
  if (ball_x < 0 || ball_x >= GRID_SIZE) {
    direction *= -1;
  }

  // Move the paddle
  paddle_y += paddle_speed;

  // Check if the paddle has reached the edge of the grid
  if (paddle_y < 0 || paddle_y >= GRID_SIZE - PADDLE_SIZE) {
    paddle_speed *= -1;
  }
}

void draw() {
  // Draw the grid
  for (int y = 0; y < GRID_SIZE; y++) {
    for (int x = 0; x < GRID_SIZE; x++) {
      if (x == ball_x && y == ball_y) {
        printf("O ");
      } else if (x == paddle_x && y == paddle_y) {
        printf("P ");
      } else {
        printf(". ");
      }
    }
    printf("\n");
  }
}

int main() {
  // Initialize the game
  initialize();

  // Game loop
  while (1) {
    // Update the game state
    update();

    // Draw the game grid
    draw();

    // Check if the game is over
    if (ball_x == paddle_x && ball_y == paddle_y) {
      printf("Game over!\n");
      break;
    }

    // Sleep for a while
    sleep(0.1);
  }

  return 0;
}