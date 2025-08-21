//GEMINI-pro DATASET v1.0 Category: Pac-Man Game Clone ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define WIDTH 28
#define HEIGHT 36
#define PACMAN_SPEED 2
#define GHOST_SPEED 1
#define NUM_GHOSTS 4
#define EMPTY ' '
#define PACMAN '@'
#define GHOST 'G'
#define WALL '#'
#define COIN '$'

char maze[HEIGHT][WIDTH];
int pac_x, pac_y;
int ghosts[NUM_GHOSTS][2];
int score;

void init_maze() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      if (y == 0 || y == HEIGHT - 1 || x == 0 || x == WIDTH - 1) {
        maze[y][x] = WALL;
      } else {
        maze[y][x] = EMPTY;
      }
    }
  }

  // Create pacman
  pac_x = WIDTH / 2;
  pac_y = HEIGHT / 2;
  maze[pac_y][pac_x] = PACMAN;

  // Create ghosts
  for (int i = 0; i < NUM_GHOSTS; i++) {
    ghosts[i][0] = rand() % (WIDTH - 2) + 1;
    ghosts[i][1] = rand() % (HEIGHT - 2) + 1;
    maze[ghosts[i][1]][ghosts[i][0]] = GHOST;
  }

  // Create coins
  for (int y = 1; y < HEIGHT - 1; y++) {
    for (int x = 1; x < WIDTH - 1; x++) {
      if (rand() % 10 == 0) {
        maze[y][x] = COIN;
      }
    }
  }
}

void draw_maze() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      printf("%c", maze[y][x]);
    }
    printf("\n");
  }
}

void move_pacman(int dx, int dy) {
  if (maze[pac_y + dy][pac_x + dx] != WALL) {
    maze[pac_y][pac_x] = EMPTY;
    pac_x += dx;
    pac_y += dy;
    maze[pac_y][pac_x] = PACMAN;

    if (maze[pac_y][pac_x] == COIN) {
      score++;
      maze[pac_y][pac_x] = EMPTY;
    }
  }
}

void move_ghosts() {
  for (int i = 0; i < NUM_GHOSTS; i++) {
    int dx = 0, dy = 0;

    if (ghosts[i][0] < pac_x) {
      dx = GHOST_SPEED;
    } else if (ghosts[i][0] > pac_x) {
      dx = -GHOST_SPEED;
    }

    if (ghosts[i][1] < pac_y) {
      dy = GHOST_SPEED;
    } else if (ghosts[i][1] > pac_y) {
      dy = -GHOST_SPEED;
    }

    if (maze[ghosts[i][1] + dy][ghosts[i][0] + dx] != WALL) {
      maze[ghosts[i][1]][ghosts[i][0]] = EMPTY;
      ghosts[i][0] += dx;
      ghosts[i][1] += dy;
      maze[ghosts[i][1]][ghosts[i][0]] = GHOST;
    }
  }
}

void check_collisions() {
  for (int i = 0; i < NUM_GHOSTS; i++) {
    if (ghosts[i][0] == pac_x && ghosts[i][1] == pac_y) {
      printf("Game Over!\n");
      exit(0);
    }
  }
}

int main() {
  srand(time(NULL));

  init_maze();

  while (1) {
    draw_maze();

    int ch = getchar();

    switch (ch) {
      case 'w':
        move_pacman(0, -PACMAN_SPEED);
        break;
      case 'a':
        move_pacman(-PACMAN_SPEED, 0);
        break;
      case 's':
        move_pacman(0, PACMAN_SPEED);
        break;
      case 'd':
        move_pacman(PACMAN_SPEED, 0);
        break;
      case 'q':
        exit(0);
        break;
    }

    move_ghosts();

    check_collisions();
  }

  return 0;
}