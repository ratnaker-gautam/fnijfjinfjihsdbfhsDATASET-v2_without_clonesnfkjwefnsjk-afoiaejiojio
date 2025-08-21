//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: irregular
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

// Player ship
int x_player = WIDTH / 2;
int y_player = HEIGHT - 1;

// Enemy ships
int x_enemy[WIDTH] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
int y_enemy[WIDTH] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

// Bullets
int x_bullet[WIDTH] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
int y_bullet[WIDTH] = {HEIGHT, HEIGHT, HEIGHT, HEIGHT, HEIGHT, HEIGHT, HEIGHT, HEIGHT, HEIGHT, HEIGHT};

// Game loop flag
int game_loop = 1;

void draw_screen() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      if (x_enemy[x] == x && y_enemy[x] == y) {
        printf("E");
      } else if (x_bullet[x] == x && y_bullet[x] == y) {
        printf("B");
      } else if (x_player == x && y_player == y) {
        printf("P");
      } else {
        printf(".");
      }
    }
    printf("\n");
  }
}

void move_enemy() {
  for (int i = 0; i < WIDTH; i++) {
    x_enemy[i] += rand() % 3 - 1;
    if (x_enemy[i] >= WIDTH - 1 || x_enemy[i] <= 0) {
      y_enemy[i]++;
    }
  }
}

void shoot_bullet() {
  for (int i = 0; i < WIDTH; i++) {
    if (y_bullet[i] <= HEIGHT - 1) {
      y_bullet[i]--;
    } else {
      x_bullet[i] = -1;
    }
  }
}

int main() {
  srand(time(NULL));

  while (game_loop) {
    draw_screen();
    move_enemy();
    shoot_bullet();

    if (rand() % 100 == 0) {
      x_player = WIDTH / 2;
      y_player = HEIGHT - 1;
    }

    if (x_player == x_enemy[0] && y_player == y_enemy[0]) {
      game_loop = 0;
    }
  }

  draw_screen();
  printf("Game Over!");

  return 0;
}