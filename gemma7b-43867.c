//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define BALL_SIZE 20

typedef struct Ball {
  int x, y;
  int dx, dy;
} Ball;

typedef struct Paddle {
  int x, y;
  int w, h;
} Paddle;

Ball ball;
Paddle player1;
Paddle player2;

void initialize() {
  srand(time(NULL));
  ball.x = WIDTH / 2;
  ball.y = HEIGHT / 2;
  ball.dx = rand() % 2 ? 1 : -1;
  ball.dy = rand() % 2 ? 1 : -1;

  player1.x = 0;
  player1.y = HEIGHT / 2 - player1.h;

  player2.x = WIDTH - player2.w;
  player2.y = HEIGHT / 2 - player2.h;
}

void move_ball() {
  ball.x += ball.dx * 0.05;
  ball.y += ball.dy * 0.05;

  if (ball.x + ball.dx * 0.05 >= WIDTH || ball.x + ball.dx * 0.05 <= 0) {
    ball.dx *= -1;
  }

  if (ball.y + ball.dy * 0.05 >= HEIGHT || ball.y + ball.dy * 0.05 <= 0) {
    ball.dy *= -1;
  }
}

void move_paddles() {
  if (ball.y < player1.y) {
    player1.y -= 1;
  } else if (ball.y > player1.y) {
    player1.y += 1;
  }

  if (ball.y < player2.y) {
    player2.y -= 1;
  } else if (ball.y > player2.y) {
    player2.y += 1;
  }
}

void draw() {
  system("cls");
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      if (x == ball.x && y == ball.y) {
        printf("O");
      } else if (x == player1.x && y == player1.y) {
        printf("P");
      } else if (x == player2.x && y == player2.y) {
        printf("Q");
      } else {
        printf(".");
      }
    }
    printf("\n");
  }
}

int main() {
  initialize();

  while (1) {
    move_ball();
    move_paddles();
    draw();

    if (ball.x == player1.x && ball.y == player1.y) {
      printf("Player 1 wins!");
      break;
    } else if (ball.x == player2.x && ball.y == player2.y) {
      printf("Player 2 wins!");
      break;
    }
  }

  return 0;
}