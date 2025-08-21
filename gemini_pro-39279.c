//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24

#define PLAYER '☺'
#define ENEMY '☻'
#define WALL '#'
#define EMPTY ' '

char map[WIDTH][HEIGHT];
int player_x, player_y;
int enemy_x, enemy_y;
int score;

void init_game() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      if (i == 0 || i == WIDTH - 1 || j == 0 || j == HEIGHT - 1) {
        map[i][j] = WALL;
      } else {
        map[i][j] = EMPTY;
      }
    }
  }

  player_x = WIDTH / 2;
  player_y = HEIGHT / 2;
  enemy_x = rand() % WIDTH;
  enemy_y = rand() % HEIGHT;
  score = 0;
}

void draw_map() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      if (i == player_x && j == player_y) {
        printf("%c", PLAYER);
      } else if (i == enemy_x && j == enemy_y) {
        printf("%c", ENEMY);
      } else {
        printf("%c", map[i][j]);
      }
    }
    printf("\n");
  }
}

void move_player(int dx, int dy) {
  if (map[player_x + dx][player_y + dy] != WALL) {
    player_x += dx;
    player_y += dy;
  }
}

void move_enemy() {
  int dx = player_x - enemy_x;
  int dy = player_y - enemy_y;
  if (abs(dx) > abs(dy)) {
    if (dx > 0) {
      enemy_x++;
    } else {
      enemy_x--;
    }
  } else {
    if (dy > 0) {
      enemy_y++;
    } else {
      enemy_y--;
    }
  }
}

int main() {
  srand(time(NULL));
  init_game();

  while (1) {
    draw_map();

    int ch = getchar();
    switch (ch) {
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

    move_enemy();

    if (player_x == enemy_x && player_y == enemy_y) {
      score++;
      enemy_x = rand() % WIDTH;
      enemy_y = rand() % HEIGHT;
    }
  }

  return 0;
}