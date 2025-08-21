//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 20
#define NUM_INVADERS 10
#define invader_speed 5
#define bullet_speed 10

typedef struct invader {
  int x;
  int y;
  int direction;
} invader;

typedef struct bullet {
  int x;
  int y;
  int direction;
} bullet;

invader invaders[NUM_INVADERS];
bullet bullets[100];

void initialize_invaders() {
  for (int i = 0; i < NUM_INVADERS; i++) {
    invaders[i].x = 0;
    invaders[i].y = BOARD_SIZE - 1;
    invaders[i].direction = 1;
  }
}

void initialize_bullets() {
  for (int i = 0; i < 100; i++) {
    bullets[i].x = -1;
    bullets[i].y = -1;
    bullets[i].direction = 0;
  }
}

void draw_board() {
  for (int y = 0; y < BOARD_SIZE; y++) {
    for (int x = 0; x < BOARD_SIZE; x++) {
      if (invaders[0].x == x && invaders[0].y == y) {
        printf("I");
      } else if (bullets[0].x == x && bullets[0].y == y) {
        printf("B");
      } else {
        printf(".");
      }
    }
    printf("\n");
  }
}

void move_invaders() {
  for (int i = 0; i < NUM_INVADERS; i++) {
    switch (invaders[i].direction) {
      case 1:
        invaders[i].x++;
        break;
      case -1:
        invaders[i].x--;
        break;
    }

    if (invaders[i].x >= BOARD_SIZE - 1 || invaders[i].x <= 0) {
      invaders[i].direction *= -1;
    }
  }
}

void move_bullets() {
  for (int i = 0; i < 100; i++) {
    switch (bullets[i].direction) {
      case 1:
        bullets[i].x++;
        break;
      case -1:
        bullets[i].x--;
        break;
    }

    if (bullets[i].x >= BOARD_SIZE - 1 || bullets[i].x <= 0) {
      bullets[i].direction *= -1;
    }
  }
}

int main() {
  initialize_invaders();
  initialize_bullets();

  while (1) {
    draw_board();
    move_invaders();
    move_bullets();

    if (invaders[0].y == 0) {
      printf("Game Over!");
      break;
    }
  }

  return 0;
}