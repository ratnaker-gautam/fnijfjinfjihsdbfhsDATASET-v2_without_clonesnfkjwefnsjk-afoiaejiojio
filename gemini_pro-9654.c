//GEMINI-pro DATASET v1.0 Category: Breakout Game Clone ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <termios.h>

#define WIDTH 80
#define HEIGHT 24
#define PADDLE_WIDTH 10

char grid[HEIGHT][WIDTH];
int paddle_pos = WIDTH / 2 - PADDLE_WIDTH / 2;
int ball_x = WIDTH / 2;
int ball_y = HEIGHT / 2;
int ball_dx = 1;
int ball_dy = -1;
int score = 0;

void init_grid() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      grid[i][j] = ' ';
    }
  }
}

void draw_grid() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      putchar(grid[i][j]);
    }
    putchar('\n');
  }
}

void move_paddle_left() {
  if (paddle_pos > 0) {
    paddle_pos--;
  }
}

void move_paddle_right() {
  if (paddle_pos < WIDTH - PADDLE_WIDTH) {
    paddle_pos++;
  }
}

void move_ball() {
  ball_x += ball_dx;
  ball_y += ball_dy;

  if (ball_x == 0 || ball_x == WIDTH - 1) {
    ball_dx = -ball_dx;
  }

  if (ball_y == 0) {
    ball_dy = -ball_dy;
  }

  if (ball_y == HEIGHT - 1 && ball_x >= paddle_pos && ball_x < paddle_pos + PADDLE_WIDTH) {
    ball_dy = -ball_dy;
    score++;
  } else if (ball_y == HEIGHT - 1) {
    printf("Game over! Score: %d\n", score);
    exit(0);
  }
}

void handle_input() {
  char c = getchar();

  if (c == 'a' || c == 'A') {
    move_paddle_left();
  } else if (c == 'd' || c == 'D') {
    move_paddle_right();
  } else if (c == 'q' || c == 'Q') {
    exit(0);
  }
}

int main() {
  srand(time(NULL));

  init_grid();
  draw_grid();

  while (1) {
    handle_input();
    move_ball();
    draw_grid();
    usleep(100000);
  }

  return 0;
}