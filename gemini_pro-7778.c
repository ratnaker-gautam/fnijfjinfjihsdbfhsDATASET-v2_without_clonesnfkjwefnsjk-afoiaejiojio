//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int map[WIDTH][HEIGHT];
int player_x, player_y;

void generate_map() {
  for (int x = 0; x < WIDTH; x++) {
    for (int y = 0; y < HEIGHT; y++) {
      map[x][y] = rand() % 2;
    }
  }
}

void print_map() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      printf("%c", map[x][y] == 0 ? ' ' : '#');
    }
    printf("\n");
  }
}

void move_player(int dx, int dy) {
  if (map[player_x + dx][player_y + dy] == 0) {
    player_x += dx;
    player_y += dy;
  }
}

int main() {
  srand(time(NULL));
  generate_map();
  player_x = WIDTH / 2;
  player_y = HEIGHT / 2;

  while (1) {
    print_map();
    printf("Player: (%d, %d)\n", player_x, player_y);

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