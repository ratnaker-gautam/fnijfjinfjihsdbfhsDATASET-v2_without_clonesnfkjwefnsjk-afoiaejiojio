//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 20

#define NUM_INvaders 10

typedef struct invader {
  int x, y;
  char direction;
  int speed;
} invader;

invader invaders[NUM_INvaders];

void initialize_invaders() {
  for (int i = 0; i < NUM_INvaders; i++) {
    invaders[i].x = WIDTH / 2 - 5 + i;
    invaders[i].y = HEIGHT - 1;
    invaders[i].direction = 'r';
    invaders[i].speed = 1;
  }
}

void move_invaders() {
  for (int i = 0; i < NUM_INvaders; i++) {
    switch (invaders[i].direction) {
      case 'r':
        invaders[i].x++;
        break;
      case 'l':
        invaders[i].x--;
        break;
      case 'u':
        invaders[i].y--;
        break;
      case 'd':
        invaders[i].y++;
        break;
    }

    if (invaders[i].x >= WIDTH - 1) {
      invaders[i].direction = 'l';
    } else if (invaders[i].x <= 0) {
      invaders[i].direction = 'r';
    }

    if (invaders[i].y <= 0) {
      invaders[i].direction = 'u';
    }
  }
}

void draw_invaders() {
  for (int i = 0; i < NUM_INvaders; i++) {
    printf("o ");
  }
  printf("\n");
}

int main() {
  initialize_invaders();

  while (1) {
    move_invaders();
    draw_invaders();

    if (invaders[0].y >= HEIGHT - 1) {
      printf("Game Over!");
      break;
    }

    sleep(0.1);
  }

  return 0;
}