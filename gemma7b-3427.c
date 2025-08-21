//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>

#define SCREEN_WIDTH 50
#define SCREEN_HEIGHT 20

typedef struct Ship {
  int x;
  int y;
  int direction;
  int speed;
} Ship;

Ship ship;

void draw_ship() {
  printf("O ");
  switch (ship.direction) {
    case 0:
      printf("||\\n");
      break;
    case 1:
      printf("|||\n");
      break;
    case 2:
      printf("||/|\n");
      break;
  }
}

void move_ship() {
  switch (ship.direction) {
    case 0:
      ship.x++;
      break;
    case 1:
      ship.y++;
      break;
    case 2:
      ship.x--;
      break;
    case 3:
      ship.y--;
      break;
  }
}

void draw_screen() {
  for (int y = 0; y < SCREEN_HEIGHT; y++) {
    for (int x = 0; x < SCREEN_WIDTH; x++) {
      if (x == ship.x && y == ship.y) {
        draw_ship();
      } else {
        printf(".");
      }
    }
    printf("\n");
  }
}

int main() {
  ship.x = SCREEN_WIDTH / 2;
  ship.y = SCREEN_HEIGHT - 1;
  ship.direction = 0;
  ship.speed = 1;

  while (1) {
    draw_screen();
    move_ship();
    sleep(ship.speed);
  }

  return 0;
}