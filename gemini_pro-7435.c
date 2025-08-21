//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24

typedef struct {
  int x, y;
  int dx, dy;
  char c;
} Object;

Object player = { WIDTH / 2, HEIGHT / 2, 0, 0, '@' };
Object enemies[10];

void init_enemies() {
  for (int i = 0; i < 10; i++) {
    enemies[i].x = rand() % WIDTH;
    enemies[i].y = rand() % HEIGHT;
    enemies[i].dx = rand() % 3 - 1;
    enemies[i].dy = rand() % 3 - 1;
    enemies[i].c = 'E';
  }
}

void move_player() {
  int c = getchar();
  switch (c) {
    case 'w': player.dy = -1; break;
    case 's': player.dy = 1; break;
    case 'a': player.dx = -1; break;
    case 'd': player.dx = 1; break;
  }
}

void move_enemies() {
  for (int i = 0; i < 10; i++) {
    enemies[i].x += enemies[i].dx;
    enemies[i].y += enemies[i].dy;

    if (enemies[i].x < 0) enemies[i].x = WIDTH - 1;
    if (enemies[i].x >= WIDTH) enemies[i].x = 0;
    if (enemies[i].y < 0) enemies[i].y = HEIGHT - 1;
    if (enemies[i].y >= HEIGHT) enemies[i].y = 0;
  }
}

void draw() {
  char grid[WIDTH][HEIGHT];
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      grid[i][j] = ' ';
    }
  }
  grid[player.x][player.y] = player.c;
  for (int i = 0; i < 10; i++) {
    grid[enemies[i].x][enemies[i].y] = enemies[i].c;
  }

  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      printf("%c", grid[i][j]);
    }
    printf("\n");
  }
}

int main() {
  srand(time(NULL));
  init_enemies();

  while (1) {
    move_player();
    move_enemies();
    draw();
  }

  return 0;
}