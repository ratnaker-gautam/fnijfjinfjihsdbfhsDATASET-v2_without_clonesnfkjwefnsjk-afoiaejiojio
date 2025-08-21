//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

char grid[HEIGHT][WIDTH];
int score;
int level;
int highscore;
int gameover;

void init_grid() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      grid[i][j] = ' ';
    }
  }
}

void print_grid() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", grid[i][j]);
    }
    printf("\n");
  }
}

void spawn_food() {
  int x, y;
  do {
    x = rand() % WIDTH;
    y = rand() % HEIGHT;
  } while (grid[y][x] != ' ');
  grid[y][x] = '*';
}

void move_snake(int dx, int dy) {
  int head_x = grid[0][0];
  int head_y = grid[0][1];
  grid[head_y][head_x] = ' ';
  head_x += dx;
  head_y += dy;

  if (head_x < 0 || head_x >= WIDTH || head_y < 0 || head_y >= HEIGHT) {
    gameover = 1;
    return;
  }

  if (grid[head_y][head_x] == '*') {
    score++;
    spawn_food();
  } else if (grid[head_y][head_x] == 'o') {
    gameover = 1;
    return;
  }

  grid[head_y][head_x] = 'o';
  memcpy(grid[1], grid[0], sizeof(char) * WIDTH);
}

void handle_input() {
  char c = getchar();
  switch (c) {
    case 'w':
      move_snake(0, -1);
      break;
    case 's':
      move_snake(0, 1);
      break;
    case 'a':
      move_snake(-1, 0);
      break;
    case 'd':
      move_snake(1, 0);
      break;
  }
}

void update() {
  handle_input();
  move_snake(0, 0);
}

void draw() {
  system("clear");
  print_grid();
  printf("Score: %d\n", score);
  printf("Level: %d\n", level);
  printf("Highscore: %d\n", highscore);
  if (gameover) {
    printf("Game over!\n");
  }
}

int main() {
  srand(time(NULL));
  init_grid();
  spawn_food();
  while (!gameover) {
    update();
    draw();
  }
  return 0;
}