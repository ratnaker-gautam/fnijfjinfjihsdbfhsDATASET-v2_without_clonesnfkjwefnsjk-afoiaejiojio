//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int map[HEIGHT][WIDTH];
int player_x, player_y;
int score;

void init_map() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      map[i][j] = 0;
    }
  }
}

void generate_food() {
  srand(time(NULL));
  int x = rand() % WIDTH;
  int y = rand() % HEIGHT;
  map[y][x] = 1;
}

void move_player(int dx, int dy) {
  if (map[player_y + dy][player_x + dx] == 1) {
    score++;
    generate_food();
  } else if (map[player_y + dy][player_x + dx] == 0) {
    map[player_y][player_x] = 0;
    player_y += dy;
    player_x += dx;
    map[player_y][player_x] = 2;
  }
}

void draw_map() {
  system("clear");
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (map[i][j] == 0) {
        printf(" ");
      } else if (map[i][j] == 1) {
        printf("*");
      } else if (map[i][j] == 2) {
        printf("O");
      }
    }
    printf("\n");
  }
  printf("Score: %d\n", score);
}

int main() {
  init_map();
  generate_food();
  player_x = WIDTH / 2;
  player_y = HEIGHT / 2;
  map[player_y][player_x] = 2;
  draw_map();

  while (1) {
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
    draw_map();
  }
  return 0;
}