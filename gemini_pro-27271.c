//GEMINI-pro DATASET v1.0 Category: Space Invaders Game Clone ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <termios.h>
#include <signal.h>
#include <stdbool.h>

#define WIDTH 80
#define HEIGHT 25
#define SHIP_X (WIDTH / 2)
#define SHIP_Y (HEIGHT - 1)
#define INVADER_COUNT 20
#define INVADER_WIDTH 3
#define INVADER_HEIGHT 2
#define SHOT_WIDTH 1
#define SHOT_HEIGHT 1

char grid[WIDTH][HEIGHT];
int ship_x, ship_y;
int invaders[INVADER_COUNT][2];
int invader_dx, invader_dy;
int shots[WIDTH][HEIGHT];
int shot_dx, shot_dy;
int score;
bool game_over;

void init_grid() {
  for (int x = 0; x < WIDTH; x++) {
    for (int y = 0; y < HEIGHT; y++) {
      grid[x][y] = ' ';
    }
  }
}

void init_ship() {
  ship_x = SHIP_X;
  ship_y = SHIP_Y;
  grid[ship_x][ship_y] = '^';
}

void init_invaders() {
  for (int i = 0; i < INVADER_COUNT; i++) {
    invaders[i][0] = rand() % (WIDTH - INVADER_WIDTH);
    invaders[i][1] = rand() % (HEIGHT - INVADER_HEIGHT);
    grid[invaders[i][0]][invaders[i][1]] = '#';
  }
}

void init_shots() {
  for (int x = 0; x < WIDTH; x++) {
    for (int y = 0; y < HEIGHT; y++) {
      shots[x][y] = 0;
    }
  }
}

void draw_grid() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      printf("%c", grid[x][y]);
    }
    printf("\n");
  }
}

void move_ship(int dx) {
  if (ship_x + dx >= 0 && ship_x + dx < WIDTH) {
    grid[ship_x][ship_y] = ' ';
    ship_x += dx;
    grid[ship_x][ship_y] = '^';
  }
}

void move_invaders() {
  for (int i = 0; i < INVADER_COUNT; i++) {
    if (invaders[i][0] + invader_dx >= 0 && invaders[i][0] + invader_dx < WIDTH) {
      grid[invaders[i][0]][invaders[i][1]] = ' ';
      invaders[i][0] += invader_dx;
      grid[invaders[i][0]][invaders[i][1]] = '#';
    } else {
      invader_dx *= -1;
      for (int i = 0; i < INVADER_COUNT; i++) {
        invaders[i][1] += invader_dy;
      }
    }
  }
}

void shoot() {
  if (shots[ship_x][ship_y] == 0) {
    shots[ship_x][ship_y] = 1;
    shot_dx = 0;
    shot_dy = -1;
  }
}

void move_shots() {
  for (int x = 0; x < WIDTH; x++) {
    for (int y = 0; y < HEIGHT; y++) {
      if (shots[x][y] > 0) {
        grid[x][y] = ' ';
        shots[x][y] += shot_dy;
        if (shots[x][y] <= 0) {
          grid[x][y] = ' ';
        } else {
          grid[x][y] = '|';
        }
      }
    }
  }
}

void check_collisions() {
  for (int i = 0; i < INVADER_COUNT; i++) {
    for (int x = 0; x < WIDTH; x++) {
      for (int y = 0; y < HEIGHT; y++) {
        if (shots[x][y] > 0 && grid[x][y] == '#') {
          grid[invaders[i][0]][invaders[i][1]] = ' ';
          invaders[i][0] = -1;
          invaders[i][1] = -1;
          shots[x][y] = 0;
          score += 10;
        }
      }
    }
  }
}

void game_loop() {
  while (!game_over) {
    draw_grid();
    printf("Score: %d\n", score);
    move_invaders();
    move_shots();
    check_collisions();
    usleep(100000);
  }
}

void signal_handler(int signum) {
  game_over = true;
}

int main() {
  srand(time(NULL));
  init_grid();
  init_ship();
  init_invaders();
  init_shots();
  invader_dx = 1;
  invader_dy = 1;
  shot_dx = 0;
  shot_dy = -1;
  score = 0;
  game_over = false;
  signal(SIGINT, signal_handler);
  game_loop();
  return 0;
}