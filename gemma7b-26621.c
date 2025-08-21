//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: imaginative
#include <stdlib.h>
#include <time.h>

#define WIDTH 1024
#define HEIGHT 768

#define PADDLE_SIZE 100

struct paddle {
  int x, y, dx, dy;
  char side;
};

void init_paddle(struct paddle *p) {
  p->x = WIDTH / 2 - PADDLE_SIZE / 2;
  p->y = HEIGHT - 20;
  p->dx = 0;
  p->dy = 0;
  p->side = 'a';
}

void move_paddle(struct paddle *p) {
  if (p->dx > 0) {
    p->x++;
  } else if (p->dx < 0) {
    p->x--;
  }
  if (p->dy > 0) {
    p->y--;
  } else if (p->dy < 0) {
    p->y++;
  }
}

int main() {
  srand(time(NULL));

  struct paddle p1, p2;
  init_paddle(&p1);
  init_paddle(&p2);

  int ball_x = WIDTH / 2;
  int ball_y = HEIGHT / 2;
  int ball_dx = rand() % 2 - 1;
  int ball_dy = rand() % 2 - 1;

  while (1) {
    move_paddle(&p1);
    move_paddle(&p2);

    if (ball_x + ball_dx >= WIDTH || ball_x + ball_dx <= 0) {
      ball_dx *= -1;
    }
    if (ball_y + ball_dy >= HEIGHT || ball_y + ball_dy <= 0) {
      ball_dy *= -1;
    }

    ball_x += ball_dx;
    ball_y += ball_dy;

    if (ball_x == p1.x && ball_y == p1.y) {
      ball_dx *= -1;
    } else if (ball_x == p2.x && ball_y == p2.y) {
      ball_dx *= -1;
    }

    sleep(0.05);
  }
}