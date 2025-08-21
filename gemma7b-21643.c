//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: energetic
#include <stdio.h>
#include <stdlib.h>

#define MAX_SPEED 5

typedef struct Paddle {
  int x;
  int y;
  int dx;
  int dy;
} Paddle;

Paddle p1, p2;

void init_paddles() {
  p1.x = 10;
  p1.y = 200;
  p1.dx = MAX_SPEED;
  p1.dy = 0;

  p2.x = 790;
  p2.y = 200;
  p2.dx = -MAX_SPEED;
  p2.dy = 0;
}

void update_paddles() {
  p1.x += p1.dx * 0.01;
  p1.y += p1.dy * 0.01;

  p2.x += p2.dx * 0.01;
  p2.y += p2.dy * 0.01;
}

void draw_paddles() {
  printf("************************************\n");
  printf("           /\n");
  printf("          ||\\n");
  printf("           \__)\n");
  printf("************************************\n");

  printf("************************************\n");
  printf("           /\\n");
  printf("          ||\\n");
  printf("           \__)\n");
  printf("************************************\n");
}

int main() {
  init_paddles();

  while (1) {
    update_paddles();
    draw_paddles();

    if (p1.x >= 800) {
      p1.dx = -MAX_SPEED;
    } else if (p1.x <= 0) {
      p1.dx = MAX_SPEED;
    }

    if (p2.x >= 800) {
      p2.dx = -MAX_SPEED;
    } else if (p2.x <= 0) {
      p2.dx = MAX_SPEED;
    }

    if (p1.y >= 400) {
      p1.dy = -MAX_SPEED;
    } else if (p1.y <= 0) {
      p1.dy = MAX_SPEED;
    }

    if (p2.y >= 400) {
      p2.dy = -MAX_SPEED;
    } else if (p2.y <= 0) {
      p2.dy = MAX_SPEED;
    }
  }

  return 0;
}