//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_OBSTACLES 50
#define MAX_ENEMIES 10

typedef struct {
  int x, y;
} Point;

typedef struct {
  Point pos;
  int dir;
} Obstacle;

typedef struct {
  Point pos;
  int hp;
  int dir;
} Enemy;

typedef struct {
  Point pos;
  int hp;
  int score;
} Player;

Player player;
Obstacle obstacles[MAX_OBSTACLES];
Enemy enemies[MAX_ENEMIES];
int num_obstacles;
int num_enemies;
int running;

void init_game() {
  srand(time(NULL));
  player.pos = (Point){WIDTH / 2, HEIGHT / 2};
  player.hp = 100;
  player.score = 0;
  num_obstacles = rand() % MAX_OBSTACLES + 1;
  for (int i = 0; i < num_obstacles; i++) {
    obstacles[i].pos = (Point){rand() % WIDTH, rand() % HEIGHT};
    obstacles[i].dir = rand() % 4;
  }
  num_enemies = rand() % MAX_ENEMIES + 1;
  for (int i = 0; i < num_enemies; i++) {
    enemies[i].pos = (Point){rand() % WIDTH, rand() % HEIGHT};
    enemies[i].hp = 100;
    enemies[i].dir = rand() % 4;
  }
  running = 1;
}

void draw_game() {
  char grid[WIDTH][HEIGHT];
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      grid[i][j] = ' ';
    }
  }
  for (int i = 0; i < WIDTH; i++) {
    grid[i][0] = '=';
    grid[i][HEIGHT - 1] = '=';
  }
  for (int i = 0; i < HEIGHT; i++) {
    grid[0][i] = '|';
    grid[WIDTH - 1][i] = '|';
  }
  for (int i = 0; i < num_obstacles; i++) {
    grid[obstacles[i].pos.x][obstacles[i].pos.y] = '#';
  }
  for (int i = 0; i < num_enemies; i++) {
    grid[enemies[i].pos.x][enemies[i].pos.y] = 'E';
  }
  grid[player.pos.x][player.pos.y] = 'P';
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", grid[j][i]);
    }
    printf("\n");
  }
}

void update_game() {
  for (int i = 0; i < num_obstacles; i++) {
    switch (obstacles[i].dir) {
      case 0:
        obstacles[i].pos.y--;
        if (obstacles[i].pos.y < 0) {
          obstacles[i].pos.y = HEIGHT - 1;
        }
        break;
      case 1:
        obstacles[i].pos.x++;
        if (obstacles[i].pos.x >= WIDTH) {
          obstacles[i].pos.x = 0;
        }
        break;
      case 2:
        obstacles[i].pos.y++;
        if (obstacles[i].pos.y >= HEIGHT) {
          obstacles[i].pos.y = 0;
        }
        break;
      case 3:
        obstacles[i].pos.x--;
        if (obstacles[i].pos.x < 0) {
          obstacles[i].pos.x = WIDTH - 1;
        }
        break;
    }
  }
  for (int i = 0; i < num_enemies; i++) {
    switch (enemies[i].dir) {
      case 0:
        enemies[i].pos.y--;
        if (enemies[i].pos.y < 0) {
          enemies[i].pos.y = HEIGHT - 1;
        }
        break;
      case 1:
        enemies[i].pos.x++;
        if (enemies[i].pos.x >= WIDTH) {
          enemies[i].pos.x = 0;
        }
        break;
      case 2:
        enemies[i].pos.y++;
        if (enemies[i].pos.y >= HEIGHT) {
          enemies[i].pos.y = 0;
        }
        break;
      case 3:
        enemies[i].pos.x--;
        if (enemies[i].pos.x < 0) {
          enemies[i].pos.x = WIDTH - 1;
        }
        break;
    }
  }
}

void handle_input() {
  char input = getchar();
  switch (input) {
    case 'w':
      player.pos.y--;
      break;
    case 'd':
      player.pos.x++;
      break;
    case 's':
      player.pos.y++;
      break;
    case 'a':
      player.pos.x--;
      break;
    case 'q':
      running = 0;
      break;
  }
}

int main() {
  init_game();
  while (running) {
    draw_game();
    update_game();
    handle_input();
    if (player.pos.x == 0 || player.pos.x == WIDTH - 1 || player.pos.y == 0 || player.pos.y == HEIGHT - 1) {
      running = 0;
      printf("You lose!\n");
    }
    if (player.hp <= 0) {
      running = 0;
      printf("You lose!\n");
    }
    for (int i = 0; i < num_enemies; i++) {
      if (player.pos.x == enemies[i].pos.x && player.pos.y == enemies[i].pos.y) {
        player.hp -= 10;
        enemies[i].hp -= 20;
        if (enemies[i].hp <= 0) {
          player.score += 10;
          enemies[i].pos.x = rand() % WIDTH;
          enemies[i].pos.y = rand() % HEIGHT;
          enemies[i].hp = 100;
        }
      }
    }
    for (int i = 0; i < num_obstacles; i++) {
      if (player.pos.x == obstacles[i].pos.x && player.pos.y == obstacles[i].pos.y) {
        running = 0;
        printf("You lose!\n");
      }
    }
  }
  return 0;
}