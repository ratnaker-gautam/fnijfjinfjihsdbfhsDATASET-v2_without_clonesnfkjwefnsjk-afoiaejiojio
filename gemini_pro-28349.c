//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define PLAYER_X 1
#define PLAYER_Y 1

char map[HEIGHT][WIDTH];
int player_x = PLAYER_X;
int player_y = PLAYER_Y;

void generate_map() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      map[y][x] = (rand() % 100 < 50) ? '#' : '.';
    }
  }
}

void print_map() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      if (x == player_x && y == player_y) {
        printf("@");
      } else {
        printf("%c", map[y][x]);
      }
    }
    printf("\n");
  }
}

void move_player(int dx, int dy) {
  int new_x = player_x + dx;
  int new_y = player_y + dy;

  if (new_x >= 0 && new_x < WIDTH && new_y >= 0 && new_y < HEIGHT && map[new_y][new_x] == '.') {
    player_x = new_x;
    player_y = new_y;
  }
}

int main() {
  srand(time(NULL));
  generate_map();

  while (1) {
    print_map();

    char input = getchar();
    switch (input) {
      case 'w':
        move_player(0, -1);
        break;
      case 'a':
        move_player(-1, 0);
        break;
      case 's':
        move_player(0, 1);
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