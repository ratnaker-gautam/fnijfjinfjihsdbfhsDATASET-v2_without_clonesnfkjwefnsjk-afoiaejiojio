//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: puzzling
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600

struct paddle {
  int x;
  int y;
  int dx;
  int dy;
};

struct ball {
  int x;
  int y;
  int dx;
  int dy;
};

void draw_paddle(struct paddle *p) {
  printf("********************\n");
  printf("  %d %d  \n", p->x, p->y);
  printf("********************\n");
}

void draw_ball(struct ball *b) {
  printf("***\n");
  printf(" %d %d ***\n", b->x, b->y);
  printf("***\n");
}

int main() {
  struct paddle player, ai;
  struct ball ball;

  player.x = WIDTH / 2 - 50;
  player.y = HEIGHT - 100;
  player.dx = 0;
  player.dy = -1;

  ai.x = WIDTH / 2 + 50;
  ai.y = HEIGHT - 100;
  ai.dx = 0;
  ai.dy = -1;

  ball.x = WIDTH / 2;
  ball.y = HEIGHT / 2;
  ball.dx = 1;
  ball.dy = -1;

  srand(time(NULL));

  while (1) {
    draw_paddle(&player);
    draw_paddle(&ai);
    draw_ball(&ball);

    if (ball.x + ball.dx > WIDTH || ball.x + ball.dx < 0) {
      ball.dx *= -1;
    }

    if (ball.y + ball.dy > HEIGHT || ball.y + ball.dy < 0) {
      ball.dy *= -1;
    }

    if (ball.x - ball.dx == player.x && ball.y == player.y) {
      ball.dx *= -1;
    }

    if (ball.x - ball.dx == ai.x && ball.y == ai.y) {
      ball.dx *= -1;
    }

    sleep(0.05);
  }

  return 0;
}