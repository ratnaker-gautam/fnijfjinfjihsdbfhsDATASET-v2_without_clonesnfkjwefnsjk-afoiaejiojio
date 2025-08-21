//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 20

typedef struct spaceship {
  int x, y;
  char direction;
} spaceship;

spaceship player;
spaceship invader[10];

void initialize() {
  player.x = WIDTH / 2;
  player.y = HEIGHT - 1;
  player.direction = ' ';

  for (int i = 0; i < 10; i++) {
    invader[i].x = rand() % WIDTH;
    invader[i].y = 0;
    invader[i].direction = ' ';
  }
}

void move_player() {
  switch (player.direction) {
    case 'w':
      player.y--;
      break;
    case 'a':
      player.x--;
      break;
    case 's':
      player.y++;
      break;
    case 'd':
      player.x++;
      break;
  }
}

void move_invaders() {
  for (int i = 0; i < 10; i++) {
    switch (invader[i].direction) {
      case 'r':
        invader[i].x++;
        break;
      case 'l':
        invader[i].x--;
        break;
      case 'u':
        invader[i].y--;
        break;
      case 'd':
        invader[i].y++;
        break;
    }
  }
}

void draw() {
  system("clear");

  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      if (x == player.x && y == player.y) {
        printf("P");
      } else if (x == invader[0].x && y == invader[0].y) {
        printf("I");
      } else if (x == invader[1].x && y == invader[1].y) {
        printf("I");
      } else if (x == invader[2].x && y == invader[2].y) {
        printf("I");
      } else {
        printf(".");
      }
    }
    printf("\n");
  }
}

int main() {
  initialize();

  while (!invader[0].y == HEIGHT - 1) {
    move_player();
    move_invaders();
    draw();

    if (invader[0].x == player.x && invader[0].y == player.y) {
      printf("Game Over!");
      break;
    }

    time_sleep(0.1);
  }

  return 0;
}