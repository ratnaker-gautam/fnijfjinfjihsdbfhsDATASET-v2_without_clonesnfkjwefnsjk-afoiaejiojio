//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 20

#define PADDLE_SIZE 10

typedef struct Paddle {
  int x, y, dx, dy;
} Paddle;

Paddle player, ai;

void initialize() {
  player.x = WIDTH / 2 - PADDLE_SIZE / 2;
  player.y = HEIGHT - PADDLE_SIZE - 1;
  player.dx = 0;
  player.dy = -1;

  ai.x = WIDTH / 2 - PADDLE_SIZE / 2;
  ai.y = 0;
  ai.dx = 0;
  ai.dy = 1;
}

void move_paddle(Paddle *paddle) {
  if (paddle->y < 0) {
    paddle->y = 0;
  } else if (paddle->y + PADDLE_SIZE > HEIGHT - 1) {
    paddle->y = HEIGHT - 1 - PADDLE_SIZE;
  } else {
    paddle->y += paddle->dy;
  }
}

void update_ai() {
  if (ai.y < player.y) {
    ai.dy = 1;
  } else if (ai.y > player.y) {
    ai.dy = -1;
  } else {
    ai.dy = 0;
  }
}

void draw_paddle(Paddle *paddle) {
  for (int x = paddle->x; x < paddle->x + PADDLE_SIZE; x++) {
    for (int y = paddle->y; y < paddle->y + PADDLE_SIZE; y++) {
      printf("o ");
    }
  }
  printf("\n");
}

int main() {
  initialize();

  while (1) {
    draw_paddle(&player);
    draw_paddle(&ai);

    update_ai();
    move_paddle(&ai);

    if (ai.x == player.x && ai.y == player.y) {
      printf("Game Over!\n");
      break;
    }

    if (player.x == WIDTH - 1) {
      printf("You Lose!\n");
      break;
    }

    if (ai.x == 0) {
      printf("You Win!\n");
      break;
    }

    sleep(1);
  }

  return 0;
}