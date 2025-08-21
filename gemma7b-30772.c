//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: cheerful
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 20

#define PLAYER_SIZE 5
#define BULLET_SIZE 3

#define LEFT_BOUND 0
#define RIGHT_BOUND WIDTH - 1

#define UP_BOUND 0
#define DOWN_BOUND HEIGHT - 1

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

Ship player;
Bullet bullets[10];

void initialize() {
  player.x = WIDTH / 2;
  player.y = HEIGHT - 1;
  player.direction = 1;
  player.health = 3;

  for (int i = 0; i < 10; i++) {
    bullets[i].x = -1;
    bullets[i].y = -1;
    bullets[i].direction = 0;
  }
}

void move_player() {
  switch (player.direction) {
    case 1:
      player.x++;
      break;
    case 2:
      player.x--;
      break;
  }

  if (player.x < LEFT_BOUND) {
    player.direction = 2;
  } else if (player.x > RIGHT_BOUND) {
    player.direction = 1;
  }
}

void shoot() {
  for (int i = 0; i < 10; i++) {
    if (bullets[i].x == -1) {
      bullets[i].x = player.x;
      bullets[i].y = player.y;
      bullets[i].direction = player.direction;
      break;
    }
  }
}

void update_bullets() {
  for (int i = 0; i < 10; i++) {
    switch (bullets[i].direction) {
      case 1:
        bullets[i].x++;
        break;
      case 2:
        bullets[i].x--;
        break;
      case 3:
        bullets[i].y--;
        break;
    }

    if (bullets[i].x < LEFT_BOUND || bullets[i].x > RIGHT_BOUND) {
      bullets[i].direction = 2;
    } else if (bullets[i].y < UP_BOUND) {
      bullets[i].direction = 3;
    }
  }
}

void draw() {
  system("clear");

  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      if (x == player.x && y == player.y) {
        printf("P");
      } else if (bullets[0].x == x && bullets[0].y == y) {
        printf("B");
      } else {
        printf(".");
      }
    }

    printf("\n");
  }

  printf("Health: %d", player.health);
  printf("\n");
}

int main() {
  initialize();

  while (player.health > 0) {
    draw();
    move_player();
    shoot();
    update_bullets();
    sleep(0.1);
  }

  draw();
  printf("Game Over!");

  return 0;
}