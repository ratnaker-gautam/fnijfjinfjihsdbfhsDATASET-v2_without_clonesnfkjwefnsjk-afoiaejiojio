//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: Donald Knuth
#include <stdio.h>
#include <stdint.h>
#include <time.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 24

void init_grid(int8_t grid[HEIGHT][WIDTH]) {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      grid[i][j] = 0;
    }
  }
}

void render_grid(int8_t grid[HEIGHT][WIDTH]) {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", " "[(grid[i][j] == 0)]);
    }
    printf("\n");
  }
}

int main(void) {
  int8_t grid[HEIGHT][WIDTH];
  init_grid(grid);
  srand(time(NULL));
  int8_t paddle_left = HEIGHT / 2;
  int8_t paddle_right = HEIGHT / 2;
  int8_t ball_x = WIDTH / 2;
  int8_t ball_y = HEIGHT / 2;
  int8_t ball_dx = 1;
  int8_t ball_dy = 1;
  while (1) {
    // Clear screen
    printf("\033[H\033[2J");
    
    // --- Update
    
    // Update ball position
    ball_x += ball_dx;
    ball_y += ball_dy;
    
    // Bounces
    if (ball_x == 0 || ball_x == WIDTH - 1) {
      ball_dx = -ball_dx;
    }
    if (ball_y == 0 || ball_y == HEIGHT - 1) {
      ball_dy = -ball_dy;
    }
    
    // Paddle collision
    if (ball_x == 1 && (ball_y >= paddle_left - 2 && ball_y <= paddle_left + 2)) {
      ball_dx = -ball_dx;
      ball_dy = (ball_y - paddle_left) / 2;
    }
    if (ball_x == WIDTH - 2 && (ball_y >= paddle_right - 2 && ball_y <= paddle_right + 2)) {
      ball_dx = -ball_dx;
      ball_dy = (ball_y - paddle_right) / 2;
    }
    
    // Move paddles
    paddle_left = (ball_y - 2) - ((rand() % 5) - 2);
    if (paddle_left < 0) paddle_left = 0;
    if (paddle_left > HEIGHT - 1) paddle_left = HEIGHT - 1;
    paddle_right = (ball_y - 2) - ((rand() % 5) - 2);
    if (paddle_right < 0) paddle_right = 0;
    if (paddle_right > HEIGHT - 1) paddle_right = HEIGHT - 1;
    
    // --- Render
    
    // Draw frame
    for (int i = 0; i < WIDTH; i++) {
      grid[0][i] = 1;
      grid[HEIGHT - 1][i] = 1;
      grid[i][0] = 1;
      grid[i][WIDTH - 1] = 1;
    }
    
    // Draw paddles
    for (int i = 0; i < 5; i++) {
      grid[paddle_left][i] = 1;
      grid[paddle_right][WIDTH - 1 - i] = 1;
    }
    
    // Draw ball
    grid[ball_y][ball_x] = 1;
    
    render_grid(grid);
    
    // Wait
    usleep(30000);
  }
}