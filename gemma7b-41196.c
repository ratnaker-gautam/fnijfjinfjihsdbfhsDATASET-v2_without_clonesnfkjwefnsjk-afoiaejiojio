//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 20

typedef struct spaceship {
  int x, y;
  char direction;
  int speed;
} spaceship;

spaceship player;
spaceship invaders[10];

void initialize() {
  player.x = WIDTH / 2;
  player.y = HEIGHT - 1;
  player.direction = ' ';
  player.speed = 0;

  for (int i = 0; i < 10; i++) {
    invaders[i].x = rand() % WIDTH;
    invaders[i].y = 0;
    invaders[i].direction = ' ';
    invaders[i].speed = 1;
  }
}

void draw() {
  system("clear");
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      if (x == player.x && y == player.y) {
        printf("P");
      } else if (x == invaders[0].x && y == invaders[0].y) {
        printf("I");
      } else {
        printf(".");
      }
    }
    printf("\n");
  }
}

void move() {
  switch (player.direction) {
    case 'w':
      player.y--;
      break;
    case 's':
      player.y++;
      break;
    case 'a':
      player.x--;
      break;
    case 'd':
      player.x++;
      break;
  }
}

void update() {
  time_t t = time(NULL);
  if (t % 2 == 0) {
    for (int i = 0; i < 10; i++) {
      invaders[i].y++;
      if (invaders[i].y == HEIGHT) {
        invaders[i].direction = 'r';
      }
    }
  }
}

int main() {
  initialize();
  draw();

  while (1) {
    move();
    update();
    draw();

    if (invaders[0].x == player.x && invaders[0].y == player.y) {
      printf("GAME OVER!");
      break;
    }

    if (player.y == 0) {
      printf("GAME OVER!");
      break;
    }
  }

  return 0;
}