//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>

#define MAX_WIDTH 80
#define MAX_HEIGHT 20

#define SHIP_WIDTH 5
#define SHIP_HEIGHT 3

#define BULLET_WIDTH 2
#define BULLET_HEIGHT 1

#define BORDER_WIDTH 2

typedef struct Ship {
  int x;
  int y;
  int direction;
  int lives;
} Ship;

void draw_ship(Ship *ship) {
  for (int y = ship->y; y < ship->y + SHIP_HEIGHT; y++) {
    for (int x = ship->x; x < ship->x + SHIP_WIDTH; x++) {
      printf("#");
    }
    printf("\n");
  }
}

void draw_border() {
  for (int y = 0; y < MAX_HEIGHT; y++) {
    for (int x = 0; x < MAX_WIDTH; x++) {
      if (x == 0 || x == MAX_WIDTH - 1) {
        printf("==");
      } else if (y == 0) {
        printf("||");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

void move_ship(Ship *ship) {
  switch (ship->direction) {
    case 0:
      ship->x++;
      break;
    case 1:
      ship->x--;
      break;
    case 2:
      ship->y++;
      break;
    case 3:
      ship->y--;
      break;
  }

  if (ship->x < 0) {
    ship->direction = 1;
  } else if (ship->x >= MAX_WIDTH - SHIP_WIDTH) {
    ship->direction = 0;
  }

  if (ship->y < 0) {
    ship->direction = 3;
  } else if (ship->y >= MAX_HEIGHT - SHIP_HEIGHT) {
    ship->direction = 2;
  }
}

int main() {
  Ship ship;
  ship.x = MAX_WIDTH / 2;
  ship.y = MAX_HEIGHT - SHIP_HEIGHT - 1;
  ship.direction = 0;
  ship.lives = 3;

  draw_border();
  draw_ship(&ship);

  move_ship(&ship);

  draw_border();
  draw_ship(&ship);

  return 0;
}