//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: detailed
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 640
#define HEIGHT 480

// Player 1 (left) paddle
#define PADDLE_WIDTH 20
#define PADDLE_HEIGHT 100
int paddle_1_x = 0;
int paddle_1_y = HEIGHT / 2 - PADDLE_HEIGHT / 2;

// Player 2 (right) paddle
#define PADDLE_WIDTH 20
#define PADDLE_HEIGHT 100
int paddle_2_x = WIDTH - PADDLE_WIDTH - 1;
int paddle_2_y = HEIGHT / 2 - PADDLE_HEIGHT / 2;

// Ball position
int ball_x = WIDTH / 2;
int ball_y = HEIGHT / 2;

// Ball speed
int ball_speed_x = 1;
int ball_speed_y = 1;

// AI opponent
int ai_speed = 3;

// Game loop flag
int game_loop = 1;

void draw_screen() {
  // Clear screen
  system("cls");

  // Draw border
  for (int x = 0; x < WIDTH; x++) {
    for (int y = 0; y < HEIGHT; y++) {
      if (x == 0 || x == WIDTH - 1 || y == 0 || y == HEIGHT - 1) {
        printf("%c", '*');
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }

  // Draw paddles
  printf("  ");
  for (int x = paddle_1_x; x < paddle_1_x + PADDLE_WIDTH; x++) {
    printf("%c", '#');
  }
  printf("\n");

  printf("  ");
  for (int x = paddle_2_x; x < paddle_2_x + PADDLE_WIDTH; x++) {
    printf("%c", '#');
  }
  printf("\n");

  // Draw ball
  printf("  *  ");
  printf("%c", '*');
  printf("  *  ");
  printf("\n");
}

void update_ball() {
  ball_x += ball_speed_x * ai_speed;
  ball_y += ball_speed_y;

  // Check if ball has hit a paddle
  if (ball_x + ball_speed_x * ai_speed >= paddle_2_x && ball_y >= paddle_2_y && ball_y <= paddle_2_y + PADDLE_HEIGHT) {
    ball_speed_x *= -1;
  } else if (ball_x <= paddle_1_x && ball_y >= paddle_1_y && ball_y <= paddle_1_y + PADDLE_HEIGHT) {
    ball_speed_x *= -1;
  }

  // Check if ball has hit the wall
  if (ball_x >= WIDTH - 1) {
    game_loop = 0;
  } else if (ball_x <= 0) {
    game_loop = 0;
  }
}

void main() {
  // Game loop
  while (game_loop) {
    draw_screen();
    update_ball();
  }

  // Game over screen
  system("cls");
  printf("Game Over!");
}