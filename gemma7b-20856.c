//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>

#define MAX_BULLETS 5
#define BULLET_SPEED 5
#define SHIP_SPEED 3
#define SHIP_WIDTH 5

char board[10][20];
int bullets[MAX_BULLETS] = {0};
int ship_x = 0;
int ship_y = 0;

void draw_board() {
  for (int y = 0; y < 10; y++) {
    for (int x = 0; x < 20; x++) {
      printf("%c ", board[y][x]);
    }
    printf("\n");
  }
}

void move_ship() {
  if (ship_x < 0) {
    ship_x = 0;
  } else if (ship_x > 19 - SHIP_WIDTH) {
    ship_x = 19 - SHIP_WIDTH;
  }

  switch (ship_y) {
    case 0:
      board[ship_y][ship_x] = 'S';
      break;
    case 1:
      board[ship_y][ship_x] = 'L';
      break;
    default:
      board[ship_y][ship_x] = 'H';
  }

  ship_x++;
}

void shoot() {
  if (bullets[0] == 0) {
    return;
  }

  bullets[0] = 0;

  int bullet_x = ship_x + 1;
  int bullet_y = ship_y;

  board[bullet_y][bullet_x] = 'B';
}

int main() {
  for (int i = 0; i < MAX_BULLETS; i++) {
    bullets[i] = -1;
  }

  ship_x = 0;
  ship_y = 0;

  draw_board();
  move_ship();
  shoot();

  draw_board();

  return 0;
}