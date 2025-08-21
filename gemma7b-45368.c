//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 20

#define LEFT_BOUND 0
#define RIGHT_BOUND WIDTH - 1

#define SHIP_SIZE 3

#define BULLET_SIZE 2

typedef struct Ship {
  int x;
  int y;
  int direction;
  int health;
} Ship;

typedef struct Bullet {
  int x;
  int y;
  int direction;
} Bullet;

Ship ship;
Bullet bullets[10];

void initialize() {
  ship.x = WIDTH / 2;
  ship.y = HEIGHT - 1;
  ship.direction = 1;
  ship.health = 3;

  for (int i = 0; i < 10; i++) {
    bullets[i].x = -1;
    bullets[i].y = -1;
  }
}

void draw() {
  system("clear");

  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      if (x == ship.x && y == ship.y) {
        printf("S");
      } else if (bullets[0].x == x && bullets[0].y == y) {
        printf("B");
      } else {
        printf(".");
      }
    }
    printf("\n");
  }

  printf("Health: %d\n", ship.health);
}

void move() {
  switch (ship.direction) {
    case 1:
      ship.x++;
      break;
    case 2:
      ship.x--;
      break;
    case 3:
      ship.y--;
      break;
    case 4:
      ship.y++;
      break;
  }

  if (ship.x < LEFT_BOUND) {
    ship.direction = 2;
  } else if (ship.x > RIGHT_BOUND) {
    ship.direction = 1;
  }
}

void shoot() {
  for (int i = 0; i < 10; i++) {
    if (bullets[i].x == -1) {
      bullets[i].x = ship.x;
      bullets[i].y = ship.y;
      bullets[i].direction = ship.direction;
      break;
    }
  }
}

int main() {
  initialize();

  while (ship.health > 0) {
    draw();
    move();
    shoot();

    sleep(0.1);
  }

  draw();
  printf("Game Over!");

  return 0;
}