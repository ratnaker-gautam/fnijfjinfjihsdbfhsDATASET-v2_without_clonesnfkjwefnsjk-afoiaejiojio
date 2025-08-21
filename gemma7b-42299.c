//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 20

typedef struct Ship {
  int x;
  int y;
  int direction;
  int speed;
} Ship;

Ship ships[5];

void draw_board() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      printf("%c ", ships[0].x == x && ships[0].y == y ? 'S' : '.');
    }
    printf("\n");
  }
}

void move_ships() {
  for (int i = 0; i < 5; i++) {
    switch (ships[i].direction) {
      case 0:
        ships[i].x++;
        break;
      case 1:
        ships[i].x--;
        break;
      case 2:
        ships[i].y++;
        break;
      case 3:
        ships[i].y--;
        break;
    }

    if (ships[i].x < 0 || ships[i].x >= WIDTH) {
      ships[i].direction = (ships[i].direction + 1) % 4;
    }

    if (ships[i].y < 0 || ships[i].y >= HEIGHT) {
      ships[i].direction = (ships[i].direction + 1) % 4;
    }
  }
}

int main() {
  srand(time(NULL));

  for (int i = 0; i < 5; i++) {
    ships[i].x = rand() % WIDTH;
    ships[i].y = rand() % HEIGHT;
    ships[i].direction = rand() % 4;
    ships[i].speed = rand() % 3 + 1;
  }

  draw_board();

  while (1) {
    move_ships();
    draw_board();

    if (ships[0].x == WIDTH - 1) {
      printf("Game Over!");
      break;
    }
  }

  return 0;
}