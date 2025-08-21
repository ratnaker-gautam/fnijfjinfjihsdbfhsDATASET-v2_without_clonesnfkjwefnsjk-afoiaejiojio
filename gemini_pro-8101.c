//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 80
#define MAP_HEIGHT 24

typedef struct {
  int x, y;
} Position;

typedef struct {
  char glyph;
  int color;
} Tile;

Tile map[MAP_WIDTH][MAP_HEIGHT];

Position player_pos;

void generate_map() {
  for (int i = 0; i < MAP_WIDTH; i++) {
    for (int j = 0; j < MAP_HEIGHT; j++) {
      if (rand() % 100 < 50) {
        map[i][j] = (Tile) {'.', 0};
      } else {
        map[i][j] = (Tile) {'#', 7};
      }
    }
  }
}

void print_map() {
  for (int i = 0; i < MAP_HEIGHT; i++) {
    for (int j = 0; j < MAP_WIDTH; j++) {
      printf("%c", map[j][i].glyph);
    }
    printf("\n");
  }
}

void move_player(int dx, int dy) {
  if (map[player_pos.x + dx][player_pos.y + dy].glyph == '.') {
    player_pos.x += dx;
    player_pos.y += dy;
  }
}

int main() {
  srand(time(NULL));
  generate_map();
  player_pos = (Position) {1, 1};

  while (1) {
    print_map();
    char input = getchar();
    switch (input) {
      case 'w': move_player(0, -1); break;
      case 'a': move_player(-1, 0); break;
      case 's': move_player(0, 1); break;
      case 'd': move_player(1, 0); break;
      case 'q': return 0;
    }
  }
}