//GEMINI-pro DATASET v1.0 Category: Breakout Game Clone ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include <termios.h>

#define CANVAS_WIDTH 64
#define CANVAS_HEIGHT 16
#define BALL_SPEED 1

struct Window
{
  int width, height;
  char data[CANVAS_WIDTH][CANVAS_HEIGHT];
};

struct Ball
{
  int x, y;
  int dx, dy;
};

struct Paddle
{
  int x, y, width;
};

bool game_over = false;
bool quit = false;
struct Window window;
struct Ball ball;
struct Paddle paddle;

void init_window()
{
  window.width = CANVAS_WIDTH;
  window.height = CANVAS_HEIGHT;
}

void init_ball()
{
  ball.x = window.width / 2;
  ball.y = window.height - 2;
  ball.dx = -BALL_SPEED;
  ball.dy = -BALL_SPEED;
}

void init_paddle()
{
  paddle.x = window.width / 2 - 3;
  paddle.y = window.height - 1;
  paddle.width = 6;
}

void draw_window()
{
  printf("\033[2J");
  printf("\033[0;0H");

  for (int y = 0; y < window.height; y++)
  {
    for (int x = 0; x < window.width; x++)
    {
      printf("%c", window.data[x][y]);
    }
    printf("\n");
  }
}

void update_window()
{
  // Clear the canvas
  for (int y = 0; y < window.height; y++)
  {
    for (int x = 0; x < window.width; x++)
    {
      window.data[x][y] = ' ';
    }
  }

  // Draw the paddle
  for (int x = 0; x < paddle.width; x++)
  {
    window.data[paddle.x + x][paddle.y] = '|';
  }

  // Draw the ball
  window.data[ball.x][ball.y] = 'o';
}

void move_ball()
{
  // Check for collision with the left or right walls
  if (ball.x <= 0 || ball.x >= window.width - 1)
  {
    ball.dx *= -1;
  }

  // Check for collision with the top wall
  if (ball.y <= 0)
  {
    ball.dy *= -1;
  }

  // Check for collision with the bottom wall
  if (ball.y >= window.height - 1)
  {
    game_over = true;
  }

  // Check for collision with the paddle
  if (ball.y == paddle.y && ball.x >= paddle.x && ball.x < paddle.x + paddle.width)
  {
    ball.dy *= -1;
  }

  // Update the ball's position
  ball.x += ball.dx;
  ball.y += ball.dy;
}

void move_paddle(int key)
{
  switch (key)
  {
  case 'a':
    if (paddle.x > 0)
    {
      paddle.x--;
    }
    break;
  case 'd':
    if (paddle.x < window.width - paddle.width - 1)
    {
      paddle.x++;
    }
    break;
  case 'q':
    quit = true;
    break;
  }
}

void handle_input()
{
  char key;
  if (read(STDIN_FILENO, &key, 1) > 0)
  {
    move_paddle(key);
  }
}

int main()
{
  init_window();
  init_ball();
  init_paddle();

  while (!game_over && !quit)
  {
    handle_input();
    move_ball();
    update_window();
    draw_window();

    usleep(10000);
  }

  return 0;
}