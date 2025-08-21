//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int map[HEIGHT][WIDTH];
int player_x, player_y;

void generate_map() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      if (rand() % 100 < 50) {
        map[y][x] = 1;  // Wall
      } else {
        map[y][x] = 0;  // Floor
      }
    }
  }
}

void place_player() {
  player_x = rand() % WIDTH;
  player_y = rand() % HEIGHT;
}

void move_player(int dx, int dy) {
  if (map[player_y + dy][player_x + dx] == 0) {
    player_x += dx;
    player_y += dy;
  }
}

void draw_map() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      if (player_x == x && player_y == y) {
        printf("@");
      } else if (map[y][x] == 1) {
        printf("#");
      } else {
        printf(".");
      }
    }
    printf("\n");
  }
}

int main() {
  srand(time(NULL));

  generate_map();
  place_player();

  while (1) {
    draw_map();

    char input = getchar();
    switch (input) {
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