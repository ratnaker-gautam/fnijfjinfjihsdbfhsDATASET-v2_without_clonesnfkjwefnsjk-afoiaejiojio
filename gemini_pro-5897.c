//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 64
#define HEIGHT 32
#define PADDLE_WIDTH 5
#define PADDLE_HEIGHT 3
#define BALL_SIZE 1

typedef struct {
  int x, y;
} Vec2;

typedef struct {
  Vec2 pos;
  Vec2 vel;
} Ball;

typedef struct {
  Vec2 pos;
  int score;
} Paddle;

void init_ball(Ball *ball) {
  ball->pos.x = WIDTH / 2;
  ball->pos.y = HEIGHT / 2;
  ball->vel.x = rand() % 4 - 2;
  ball->vel.y = rand() % 4 - 2;
}

void init_paddle(Paddle *paddle) {
  paddle->pos.x = 0;
  paddle->pos.y = HEIGHT / 2;
  paddle->score = 0;
}

void draw_ball(Ball *ball) {
  printf("%c", '@');
}

void draw_paddle(Paddle *paddle) {
  for (int i = 0; i < PADDLE_HEIGHT; i++) {
    printf("%c\n", '|');
  }
}

void update_ball(Ball *ball, Paddle *paddle) {
  ball->pos.x += ball->vel.x;
  ball->pos.y += ball->vel.y;

  // Check if the ball hit the left wall
  if (ball->pos.x < 0) {
    ball->vel.x = -ball->vel.x;
    paddle->score++;
  }

  // Check if the ball hit the right wall
  if (ball->pos.x > WIDTH - 1) {
    ball->vel.x = -ball->vel.x;
    paddle->score++;
  }

  // Check if the ball hit the top or bottom wall
  if (ball->pos.y < 0 || ball->pos.y > HEIGHT - 1) {
    ball->vel.y = -ball->vel.y;
  }

  // Check if the ball hit the paddle
  if (ball->pos.x == PADDLE_WIDTH && ball->pos.y >= paddle->pos.y && ball->pos.y <= paddle->pos.y + PADDLE_HEIGHT - 1) {
    ball->vel.x = -ball->vel.x;
  }
}

void update_paddle(Paddle *paddle, int key) {
  switch (key) {
    case 'w':
      paddle->pos.y--;
      break;
    case 's':
      paddle->pos.y++;
      break;
  }

  // Keep the paddle within the screen
  if (paddle->pos.y < 0) {
    paddle->pos.y = 0;
  } else if (paddle->pos.y > HEIGHT - PADDLE_HEIGHT) {
    paddle->pos.y = HEIGHT - PADDLE_HEIGHT;
  }
}

void ai_paddle(Paddle *paddle, Ball *ball) {
  // Move the paddle towards the ball
  if (ball->pos.y > paddle->pos.y + PADDLE_HEIGHT / 2) {
    paddle->pos.y++;
  } else if (ball->pos.y < paddle->pos.y + PADDLE_HEIGHT / 2) {
    paddle->pos.y--;
  }

  // Keep the paddle within the screen
  if (paddle->pos.y < 0) {
    paddle->pos.y = 0;
  } else if (paddle->pos.y > HEIGHT - PADDLE_HEIGHT) {
    paddle->pos.y = HEIGHT - PADDLE_HEIGHT;
  }
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the ball and paddle
  Ball ball;
  Paddle paddle;
  init_ball(&ball);
  init_paddle(&paddle);

  // Main game loop
  while (1) {
    // Clear the screen
    printf("\033[2J");

    // Draw the ball and paddle
    draw_ball(&ball);
    draw_paddle(&paddle);

    // Update the ball and paddle
    update_ball(&ball, &paddle);
    ai_paddle(&paddle, &ball);

    // Print the scores
    printf("Player: %d\nAI: %d\n", paddle.score, paddle.score);

    // Check if the player has won or lost
    if (paddle.score == 10) {
      printf("You win!\n");
      break;
    } else if (paddle.score == -10) {
      printf("You lose!\n");
      break;
    }

    // Wait for the player to press a key
    int key = getchar();

    // Update the paddle based on the key press
    update_paddle(&paddle, key);
  }

  return 0;
}