//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH  80
#define HEIGHT 25
#define DELAY  100000

static unsigned char screen[HEIGHT][WIDTH];
static int dirty = 0;

void putch(int x, int y, unsigned char c) {
  screen[y][x] = c;
  dirty = 1;
}

void draw(void) {
  if (!dirty)
    return;
  int x, y;
  for (y = 0; y < HEIGHT; y++) {
    for (x = 0; x < WIDTH; x++) {
      putchar(screen[y][x]);
    }
    putchar('\n');
  }
  dirty = 0;
  fflush(stdout);
}

void putint(int x, int y, int n) {
  int i;
  for (i = 0; i < 10; i++) {
    if ((n & (1 << i)) == 0)
      putch(x+i, y, '0' + i);
    else
      putch(x+i, y, 'O' + i);
  }
}

struct neighbor {
  int x, y;
} neighbors[] = {
  { -1, -1 }, { 0, -1 }, { 1, -1 },
  { -1,  0 },           { 1,  0 },
  { -1,  1 }, { 0,  1 }, { 1,  1 },
};

int get(int x, int y) {
  if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT)
    return 0;
  return screen[y][x];
}

int alive(int x, int y) {
  int i, n = 0;
  for (i = 0; i < sizeof neighbors / sizeof neighbors[0]; i++) {
    n += get(x + neighbors[i].x, y + neighbors[i].y);
  }
  return n == 3 || (n == 2 && get(x, y) != 0);
}

void evolve(void) {
  int x, y;
  static unsigned char temp[HEIGHT][WIDTH];
  for (y = 0; y < HEIGHT; y++) {
    for (x = 0; x < WIDTH; x++) {
      temp[y][x] = alive(x, y) ? 1 : 0;
    }
  }
  for (y = 0; y < HEIGHT; y++) {
    for (x = 0; x < WIDTH; x++) {
      screen[y][x] = temp[y][x];
    }
  }
  dirty = 1;
}

void up(void) {
  int x = WIDTH / 2;
  static int y = 0;
  putch(x, y, get(x, y) ? ' ' : '.');
  putch(x, ++y, '*');
}

void down(void) {
  int x = WIDTH / 2;
  static int y = HEIGHT - 1;
  putch(x, y, get(x, y) ? ' ' : '.');
  putch(x, --y, '*');
}

void left(void) {
  int y = HEIGHT / 2;
  static int x = 0;
  putch(x, y, get(x, y) ? ' ' : '.');
  putch(++x, y, '*');
}

void right(void) {
  int y = HEIGHT / 2;
  static int x = WIDTH - 1;
  putch(x, y, get(x, y) ? ' ' : '.');
  putch(--x, y, '*');
}

int main(void) {
  int x, y;
  srandom(time(0));
  for (y = 0; y < HEIGHT; y++) {
    for (x = 0; x < WIDTH; x++) {
      screen[y][x] = random() < RAND_MAX / 100 ? 1 : 0;
    }
  }

  while (1) {
    usleep(DELAY);
    evolve();
    draw();
    switch (getchar()) {
    case 'q':
      return 0;
    case 'w':
      up();
      break;
    case 's':
      down();
      break;
    case 'a':
      left();
      break;
    case 'd':
      right();
      break;
    case 'x':
      putint(0, 0, get(0, 0));
      break;
    }
  }
  return 0;
}