//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int map[WIDTH][HEIGHT];

typedef struct {
  int x, y;
} Position;

typedef struct {
  int hp, atk, def;
  Position pos;
} Entity;

Entity player;

void init_map() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      map[i][j] = rand() % 2;
    }
  }
}

void print_map() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      if (player.pos.x == i && player.pos.y == j) {
        printf("@");
      } else if (map[i][j] == 1) {
        printf("#");
      } else {
        printf(".");
      }
    }
    printf("\n");
  }
}

void move_player(int dx, int dy) {
  if (player.pos.x + dx < 0 || player.pos.x + dx >= WIDTH ||
      player.pos.y + dy < 0 || player.pos.y + dy >= HEIGHT) {
    return;
  }
  if (map[player.pos.x + dx][player.pos.y + dy] == 1) {
    return;
  }
  player.pos.x += dx;
  player.pos.y += dy;
}

int main() {
  srand(time(NULL));

  init_map();
  player.pos.x = WIDTH / 2;
  player.pos.y = HEIGHT / 2;

  while (1) {
    print_map();

    char c = getchar();
    switch (c) {
      case 'w':
        move_player(0, -1);
        break;
      case 's':
        move_player(0, 1);
        break;
      case 'a':
        move_player(-1, 0);
        break;
      case 'd':
        move_player(1, 0);
        break;
      case 'q':
        return 0;
    }
  }

  return 0;
}