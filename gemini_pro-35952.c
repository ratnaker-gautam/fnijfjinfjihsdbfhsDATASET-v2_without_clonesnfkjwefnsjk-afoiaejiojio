//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Rogue-like game.

#define MAP_WIDTH 80
#define MAP_HEIGHT 25

char map[MAP_HEIGHT][MAP_WIDTH];
int player_x, player_y;

void init_map() {
  for (int y = 0; y < MAP_HEIGHT; y++) {
    for (int x = 0; x < MAP_WIDTH; x++) {
      map[y][x] = '.';
    }
  }

  // Place the player in the center of the map.
  player_x = MAP_WIDTH / 2;
  player_y = MAP_HEIGHT / 2;
}

void draw_map() {
  for (int y = 0; y < MAP_HEIGHT; y++) {
    for (int x = 0; x < MAP_WIDTH; x++) {
      printf("%c", map[y][x]);
    }
    printf("\n");
  }
}

void move_player(int dx, int dy) {
  int new_x = player_x + dx;
  int new_y = player_y + dy;

  if (new_x >= 0 && new_x < MAP_WIDTH && new_y >= 0 && new_y < MAP_HEIGHT) {
    player_x = new_x;
    player_y = new_y;
  }
}

void play_game() {
  while (1) {
    draw_map();

    // Get the player's input.
    char c = getchar();

    // Move the player based on the input.
    switch (c) {
      case 'h':
        move_player(-1, 0);
        break;
      case 'j':
        move_player(0, 1);
        break;
      case 'k':
        move_player(0, -1);
        break;
      case 'l':
        move_player(1, 0);
        break;
      case 'q':
        exit(0);
        break;
    }
  }
}

int main() {
  init_map();
  play_game();

  return 0;
}