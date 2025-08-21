//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24

#define PLAYER_X 40
#define PLAYER_Y 22

#define ENEMY_COUNT 10

typedef struct {
  int x;
  int y;
} Point;

typedef struct {
  Point pos;
  int health;
} Enemy;

typedef struct {
  Point pos;
  int score;
  int lives;
} Player;

Player player;
Enemy enemies[ENEMY_COUNT];

void init_game() {
  srand(time(NULL));
  player.pos.x = PLAYER_X;
  player.pos.y = PLAYER_Y;
  player.score = 0;
  player.lives = 3;
  for (int i = 0; i < ENEMY_COUNT; i++) {
    enemies[i].pos.x = rand() % WIDTH;
    enemies[i].pos.y = rand() % HEIGHT;
    enemies[i].health = 1;
  }
}

void draw_game() {
  system("clear");
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      if (x == player.pos.x && y == player.pos.y) {
        printf("@");
      } else if (x == player.pos.x && y == player.pos.y - 1) {
        printf("^");
      } else {
        for (int i = 0; i < ENEMY_COUNT; i++) {
          if (x == enemies[i].pos.x && y == enemies[i].pos.y) {
            printf("E");
            break;
          }
        }
        if (x == 0 || x == WIDTH - 1 || y == 0) {
          printf("#");
        } else {
          printf(" ");
        }
      }
    }
    printf("\n");
  }
  printf("Score: %d Lives: %d\n", player.score, player.lives);
}

void update_game() {
  char input = getchar();
  switch (input) {
    case 'w':
      if (player.pos.y > 1) player.pos.y--;
      break;
    case 's':
      if (player.pos.y < HEIGHT - 2) player.pos.y++;
      break;
    case 'a':
      if (player.pos.x > 1) player.pos.x--;
      break;
    case 'd':
      if (player.pos.x < WIDTH - 2) player.pos.x++;
      break;
  }
  for (int i = 0; i < ENEMY_COUNT; i++) {
    if (rand() % 10 == 0) {
      enemies[i].pos.x += rand() % 3 - 1;
      enemies[i].pos.y += rand() % 3 - 1;
      if (enemies[i].pos.x < 0) enemies[i].pos.x = 0;
      if (enemies[i].pos.x >= WIDTH) enemies[i].pos.x = WIDTH - 1;
      if (enemies[i].pos.y < 0) enemies[i].pos.y = 0;
      if (enemies[i].pos.y >= HEIGHT) enemies[i].pos.y = HEIGHT - 1;
    }
  }
}

int check_collisions() {
  for (int i = 0; i < ENEMY_COUNT; i++) {
    if (player.pos.x == enemies[i].pos.x && player.pos.y == enemies[i].pos.y) {
      player.lives--;
      enemies[i].health = 0;
      return 1;
    }
  }
  return 0;
}

int main() {
  init_game();
  while (player.lives > 0) {
    draw_game();
    update_game();
    if (check_collisions()) {
      printf("Game over!\n");
      break;
    }
  }
  return 0;
}