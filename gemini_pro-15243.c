//GEMINI-pro DATASET v1.0 Category: Pac-Man Game Clone ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <assert.h>

#define MAP_W 28
#define MAP_H 36
#define PAC_SIZE 1

const char wall = '#';
const char player = '@';
const char food = '.';
const char empty = ' ';

char map[MAP_H][MAP_W];

int player_x, player_y;
int score = 0;

void init_map() {
  int i, j;
  for (i = 0; i < MAP_H; i++) {
    for (j = 0; j < MAP_W; j++) {
      if (i == 0 || i == MAP_H - 1 || j == 0 || j == MAP_W - 1) {
        map[i][j] = wall;
      } else {
        map[i][j] = empty;
      }
    }
  }

  map[1][1] = food;
  map[MAP_H - 2][MAP_W - 2] = food;

  player_x = MAP_W / 2;
  player_y = MAP_H / 2;
}

void print_map() {
  int i, j;
  for (i = 0; i < MAP_H; i++) {
    for (j = 0; j < MAP_W; j++) {
      if (i == player_y && j == player_x) {
        printf("%c", player);
      } else {
        printf("%c", map[i][j]);
      }
    }
    printf("\n");
  }
}

int move_player(int dx, int dy) {
  int new_x = player_x + dx;
  int new_y = player_y + dy;

  if (map[new_y][new_x] == wall) {
    return 0;
  }

  player_x = new_x;
  player_y = new_y;

  if (map[new_y][new_x] == food) {
    score++;
    map[new_y][new_x] = empty;
  }

  return 1;
}

int main() {
  int ch;
  struct termios oldt, newt;
  tcgetattr(STDIN_FILENO, &oldt);
  newt = oldt;
  newt.c_lflag &= ~(ICANON | ECHO);
  tcsetattr(STDIN_FILENO, TCSANOW, &newt);

  init_map();

  while (1) {
    print_map();

    ch = getchar();

    switch (ch) {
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
        goto quit;
      default:
        break;
    }
  }

quit:
  tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
  return 0;
}