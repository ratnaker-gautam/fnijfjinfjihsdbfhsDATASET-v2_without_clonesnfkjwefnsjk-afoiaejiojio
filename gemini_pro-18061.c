//GEMINI-pro DATASET v1.0 Category: Game ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAP_WIDTH 80
#define MAP_HEIGHT 24
#define PLAYER_X 40
#define PLAYER_Y 12

char map[MAP_HEIGHT][MAP_WIDTH];
int player_x = PLAYER_X;
int player_y = PLAYER_Y;
int score = 0;
int lives = 3;

void draw_map() {
  for (int y = 0; y < MAP_HEIGHT; y++) {
    for (int x = 0; x < MAP_WIDTH; x++) {
      if (x == player_x && y == player_y) {
        printf("@");
      } else if (map[y][x] == 'X') {
        printf("#");
      } else if (map[y][x] == 'O') {
        printf("*");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

void update_map() {
  for (int y = 0; y < MAP_HEIGHT; y++) {
    for (int x = 0; x < MAP_WIDTH; x++) {
      if (map[y][x] == 'O') {
        if (rand() % 100 < 10) {
          map[y][x] = ' ';
        }
      } else if (map[y][x] == ' ') {
        if (rand() % 100 < 1) {
          map[y][x] = 'O';
        }
      }
    }
  }
}

void move_player(int dx, int dy) {
  if (map[player_y + dy][player_x + dx] != 'X') {
    player_x += dx;
    player_y += dy;
  }
}

void check_collisions() {
  if (map[player_y][player_x] == 'O') {
    score++;
    map[player_y][player_x] = ' ';
  }
}

void game_loop() {
  while (lives > 0) {
    draw_map();
    printf("Score: %d\nLives: %d\n", score, lives);
    char input = getchar();
    switch (input) {
      case 'a':
        move_player(-1, 0);
        break;
      case 'd':
        move_player(1, 0);
        break;
      case 'w':
        move_player(0, -1);
        break;
      case 's':
        move_player(0, 1);
        break;
      case 'q':
        exit(0);
        break;
    }
    update_map();
    check_collisions();
  }
  printf("Game over! Your score was %d.\n", score);
}

int main() {
  srand(time(NULL));
  for (int y = 0; y < MAP_HEIGHT; y++) {
    for (int x = 0; x < MAP_WIDTH; x++) {
      if (y == 0 || y == MAP_HEIGHT - 1 || x == 0 || x == MAP_WIDTH - 1) {
        map[y][x] = 'X';
      } else if (rand() % 100 < 5) {
        map[y][x] = 'X';
      } else if (rand() % 100 < 10) {
        map[y][x] = 'O';
      } else {
        map[y][x] = ' ';
      }
    }
  }
  game_loop();
  return 0;
}