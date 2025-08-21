//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LEFT 0
#define RIGHT 1
#define UP 2
#define DOWN 3

#define NUM_INvadERS 10
#define invader_speed 5
#define invader_width 20

struct invader {
  int x;
  int y;
  int direction;
};

void draw_invaders(struct invader invaders[]) {
  for (int i = 0; i < NUM_INvadERS; i++) {
    printf(" ");
    for (int j = 0; j < invader_width; j++) {
      if (invaders[i].x == j && invaders[i].y == 0) {
        printf("#");
      } else {
        printf(".");
      }
    }
    printf("\n");
  }
}

int main() {
  struct invader invaders[NUM_INvadERS];
  for (int i = 0; i < NUM_INvadERS; i++) {
    invaders[i].x = i;
    invaders[i].y = 0;
    invaders[i].direction = RIGHT;
  }

  int game_over = 0;
  time_t start_time = time(NULL);

  while (!game_over) {
    draw_invaders(invaders);

    // Move invaders
    for (int i = 0; i < NUM_INvadERS; i++) {
      switch (invaders[i].direction) {
        case LEFT:
          invaders[i].x--;
          break;
        case RIGHT:
          invaders[i].x++;
          break;
        case UP:
          invaders[i].y--;
          break;
        case DOWN:
          invaders[i].y++;
          break;
      }

      if (invaders[i].x < 0) {
        invaders[i].direction = RIGHT;
      } else if (invaders[i].x >= invader_width - 1) {
        invaders[i].direction = LEFT;
      }

      if (invaders[i].y < 0) {
        invaders[i].direction = DOWN;
      } else if (invaders[i].y >= 10) {
        game_over = 1;
      }
    }

    sleep(1);
  }

  draw_invaders(invaders);
  printf("Game Over!");

  return 0;
}