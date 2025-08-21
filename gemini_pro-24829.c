//GEMINI-pro DATASET v1.0 Category: Pac-Man Game Clone ; Style: all-encompassing
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 28
#define HEIGHT 31
#define PACMAN 'P'
#define WALL '#'
#define FOOD '.'
#define GHOST 'G'

char map[HEIGHT][WIDTH];
int pacman_x, pacman_y;
int ghost_x[4], ghost_y[4];
int score;
int lives;

void init_map() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
        map[i][j] = WALL;
      } else {
        map[i][j] = FOOD;
      }
    }
  }

  // Create pacman
  pacman_x = 1;
  pacman_y = 1;
  map[pacman_y][pacman_x] = PACMAN;

  // Create ghosts
  for (int i = 0; i < 4; i++) {
    ghost_x[i] = rand() % (WIDTH - 2) + 1;
    ghost_y[i] = rand() % (HEIGHT - 2) + 1;
    map[ghost_y[i]][ghost_x[i]] = GHOST;
  }

  // Initialize score and lives
  score = 0;
  lives = 3;
}

void print_map() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", map[i][j]);
    }
    printf("\n");
  }
}

bool check_collision(int x, int y) {
  if (map[y][x] == WALL) {
    return true;
  }
  for (int i = 0; i < 4; i++) {
    if (x == ghost_x[i] && y == ghost_y[i]) {
      return true;
    }
  }
  return false;
}

void move_pacman(int dx, int dy) {
  int next_x = pacman_x + dx;
  int next_y = pacman_y + dy;

  if (!check_collision(next_x, next_y)) {
    map[pacman_y][pacman_x] = FOOD;
    pacman_x = next_x;
    pacman_y = next_y;
    map[pacman_y][pacman_x] = PACMAN;

    if (map[pacman_y][pacman_x] == FOOD) {
      score++;
    }
  }
}

void move_ghosts() {
  for (int i = 0; i < 4; i++) {
    int dx[4] = {-1, 0, 1, 0};
    int dy[4] = {0, -1, 0, 1};
    int random_direction = rand() % 4;

    int next_x = ghost_x[i] + dx[random_direction];
    int next_y = ghost_y[i] + dy[random_direction];

    if (!check_collision(next_x, next_y)) {
      map[ghost_y[i]][ghost_x[i]] = FOOD;
      ghost_x[i] = next_x;
      ghost_y[i] = next_y;
      map[ghost_y[i]][ghost_x[i]] = GHOST;

      if (ghost_x[i] == pacman_x && ghost_y[i] == pacman_y) {
        lives--;
        init_map();
      }
    }
  }
}

int main() {
  srand(time(NULL));

  init_map();

  while (lives > 0) {
    print_map();

    printf("Score: %d\n", score);
    printf("Lives: %d\n", lives);

    char input;
    scanf(" %c", &input);

    switch (input) {
      case 'w':
        move_pacman(0, -1);
        break;
      case 'a':
        move_pacman(-1, 0);
        break;
      case 's':
        move_pacman(0, 1);
        break;
      case 'd':
        move_pacman(1, 0);
        break;
    }

    move_ghosts();
  }

  printf("Game over!\n");
  printf("Your score: %d\n", score);

  return 0;
}