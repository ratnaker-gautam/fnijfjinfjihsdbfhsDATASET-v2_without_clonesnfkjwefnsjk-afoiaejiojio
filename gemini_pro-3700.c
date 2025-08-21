//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

#define PLAYER_X 40
#define PLAYER_Y 12

#define ENEMY_COUNT 10

typedef struct {
  int x;
  int y;
  int dx;
  int dy;
} Enemy;

Enemy enemies[ENEMY_COUNT];

void init_enemies() {
  for (int i = 0; i < ENEMY_COUNT; i++) {
    enemies[i].x = rand() % WIDTH;
    enemies[i].y = rand() % HEIGHT;
    enemies[i].dx = rand() % 3 - 1;
    enemies[i].dy = rand() % 3 - 1;
  }
}

void move_enemies() {
  for (int i = 0; i < ENEMY_COUNT; i++) {
    enemies[i].x += enemies[i].dx;
    enemies[i].y += enemies[i].dy;

    if (enemies[i].x < 0 || enemies[i].x >= WIDTH) {
      enemies[i].dx = -enemies[i].dx;
    }
    if (enemies[i].y < 0 || enemies[i].y >= HEIGHT) {
      enemies[i].dy = -enemies[i].dy;
    }
  }
}

void draw_enemies() {
  for (int i = 0; i < ENEMY_COUNT; i++) {
    printf("E");
  }
}

void draw_player() {
  printf("@");
}

void draw_screen() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      if (x == PLAYER_X && y == PLAYER_Y) {
        draw_player();
      } else {
        draw_enemies();
      }
    }
    printf("\n");
  }
}

int main() {
  srand(time(NULL));

  init_enemies();

  while (1) {
    move_enemies();
    draw_screen();
    SDL_Delay(100);
  }

  return 0;
}