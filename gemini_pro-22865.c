//GEMINI-pro DATASET v1.0 Category: Game ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
  int x, y;
} point;

typedef struct {
  point *p;
  int len;
} snake;

typedef struct {
  int w, h;
} board;

void init_board(board *b, int w, int h) {
  b->w = w;
  b->h = h;
}

void init_snake(snake *s, point *p, int len) {
  s->p = p;
  s->len = len;
}

void draw_board(board *b) {
  for (int i = 0; i < b->h; i++) {
    for (int j = 0; j < b->w; j++) {
      printf("%c", j == 0 || j == b->w - 1 || i == 0 || i == b->h - 1 ? '#' : ' ');
    }
    printf("\n");
  }
}

void draw_snake(snake *s) {
  for (int i = 0; i < s->len; i++) {
    printf("%c", i == 0 ? 'H' : 'o');
  }
  printf("\n");
}

void move_snake(snake *s, int dx, int dy) {
  for (int i = s->len - 1; i > 0; i--) {
    s->p[i].x = s->p[i - 1].x;
    s->p[i].y = s->p[i - 1].y;
  }
  s->p[0].x += dx;
  s->p[0].y += dy;
}

int main() {
  srand(time(NULL));
  board b;
  init_board(&b, 20, 20);
  snake s;
  point p[10];
  for (int i = 0; i < 10; i++) {
    p[i].x = i;
    p[i].y = 0;
  }
  init_snake(&s, p, 10);
  while (1) {
    draw_board(&b);
    draw_snake(&s);
    int dx = rand() % 3 - 1;
    int dy = rand() % 3 - 1;
    move_snake(&s, dx, dy);
  }
  return 0;
}