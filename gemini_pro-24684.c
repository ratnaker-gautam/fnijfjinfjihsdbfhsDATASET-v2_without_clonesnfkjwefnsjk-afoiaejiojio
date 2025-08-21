//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define PADDLE_WIDTH 5
#define BALL_SIZE 2

typedef struct {
  int x, y;
} Point;

typedef struct {
  Point pos;
  int vel_x, vel_y;
} Ball;

typedef struct {
  Point pos;
  int vel_y;
} Paddle;

void init_game(Ball *ball, Paddle *paddle1, Paddle *paddle2) {
  ball->pos.x = WIDTH / 2;
  ball->pos.y = HEIGHT / 2;
  ball->vel_x = 1;
  ball->vel_y = 1;

  paddle1->pos.x = 0;
  paddle1->pos.y = HEIGHT / 2;
  paddle1->vel_y = 0;

  paddle2->pos.x = WIDTH - PADDLE_WIDTH;
  paddle2->pos.y = HEIGHT / 2;
  paddle2->vel_y = 0;
}

void update_ball(Ball *ball, Paddle *paddle1, Paddle *paddle2) {
  // Check for collisions with the walls
  if (ball->pos.x <= 0 || ball->pos.x >= WIDTH) {
    ball->vel_x *= -1;
  } else if (ball->pos.y <= 0 || ball->pos.y >= HEIGHT) {
    ball->vel_y *= -1;
  }

  // Check for collisions with the paddles
  if (ball->pos.x <= paddle1->pos.x + PADDLE_WIDTH &&
      ball->pos.y >= paddle1->pos.y &&
      ball->pos.y <= paddle1->pos.y + PADDLE_WIDTH) {
    ball->vel_x *= -1;
  } else if (ball->pos.x >= paddle2->pos.x - PADDLE_WIDTH &&
             ball->pos.y >= paddle2->pos.y &&
             ball->pos.y <= paddle2->pos.y + PADDLE_WIDTH) {
    ball->vel_x *= -1;
  }

  // Move the ball
  ball->pos.x += ball->vel_x;
  ball->pos.y += ball->vel_y;
}

void update_paddle1(Paddle *paddle, int key) {
  switch (key) {
    case 'w':
      paddle->vel_y = -1;
      break;
    case 's':
      paddle->vel_y = 1;
      break;
    default:
      paddle->vel_y = 0;
  }

  // Limit the paddle's movement
  if (paddle->pos.y <= 0) {
    paddle->pos.y = 0;
  } else if (paddle->pos.y >= HEIGHT - PADDLE_WIDTH) {
    paddle->pos.y = HEIGHT - PADDLE_WIDTH;
  }

  // Move the paddle
  paddle->pos.y += paddle->vel_y;
}

void update_paddle2(Paddle *paddle, Ball *ball) {
  // Move the paddle towards the ball
  if (paddle->pos.y > ball->pos.y) {
    paddle->vel_y = -1;
  } else if (paddle->pos.y < ball->pos.y) {
    paddle->vel_y = 1;
  } else {
    paddle->vel_y = 0;
  }

  // Limit the paddle's movement
  if (paddle->pos.y <= 0) {
    paddle->pos.y = 0;
  } else if (paddle->pos.y >= HEIGHT - PADDLE_WIDTH) {
    paddle->pos.y = HEIGHT - PADDLE_WIDTH;
  }

  // Move the paddle
  paddle->pos.y += paddle->vel_y;
}

void draw_game(Ball *ball, Paddle *paddle1, Paddle *paddle2) {
  // Clear the screen
  system("clear");

  // Draw the walls
  for (int i = 0; i < WIDTH; i++) {
    printf("#");
  }
  printf("\n");
  for (int i = 0; i < HEIGHT - 2; i++) {
    printf("#");
    for (int j = 0; j < WIDTH - 2; j++) {
      if (i == ball->pos.y - 1 && j == ball->pos.x - 1) {
        printf("O");
      } else if (j >= paddle1->pos.x && j < paddle1->pos.x + PADDLE_WIDTH &&
                 i >= paddle1->pos.y && i < paddle1->pos.y + PADDLE_WIDTH) {
        printf("|");
      } else if (j >= paddle2->pos.x && j < paddle2->pos.x + PADDLE_WIDTH &&
                 i >= paddle2->pos.y && i < paddle2->pos.y + PADDLE_WIDTH) {
        printf("|");
      } else {
        printf(" ");
      }
    }
    printf("#\n");
  }
  for (int i = 0; i < WIDTH; i++) {
    printf("#");
  }
  printf("\n");
}

int main() {
  // Initialize the game
  Ball ball;
  Paddle paddle1;
  Paddle paddle2;
  init_game(&ball, &paddle1, &paddle2);

  // Main game loop
  while (1) {
    // Update the game state
    update_ball(&ball, &paddle1, &paddle2);
    update_paddle1(&paddle1, getchar());
    update_paddle2(&paddle2, &ball);

    // Draw the game
    draw_game(&ball, &paddle1, &paddle2);

    // Sleep for a bit to slow down the game
    usleep(10000);
  }

  return 0;
}