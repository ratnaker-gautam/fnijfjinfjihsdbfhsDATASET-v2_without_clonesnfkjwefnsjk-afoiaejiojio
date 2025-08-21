//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int map[WIDTH][HEIGHT];
int player_x, player_y;
int score;

void init_game() {
  for (int x = 0; x < WIDTH; x++) {
    for (int y = 0; y < HEIGHT; y++) {
      map[x][y] = 0;
    }
  }

  player_x = WIDTH / 2;
  player_y = HEIGHT / 2;
  score = 0;
}

void draw_map() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      if (x == player_x && y == player_y) {
        printf("@");
      } else if (map[x][y] == 1) {
        printf("#");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

void update_game() {
  int ch = getchar();

  switch (ch) {
    case 'w':
      player_y--;
      break;
    case 's':
      player_y++;
      break;
    case 'a':
      player_x--;
      break;
    case 'd':
      player_x++;
      break;
  }

  if (player_x < 0) player_x = 0;
  if (player_x >= WIDTH) player_x = WIDTH - 1;
  if (player_y < 0) player_y = 0;
  if (player_y >= HEIGHT) player_y = HEIGHT - 1;

  if (map[player_x][player_y] == 1) {
    score++;
    map[player_x][player_y] = 0;
  }
}

int main() {
  srand(time(NULL));

  init_game();

  while (1) {
    draw_map();
    update_game();
  }

  return 0;
}